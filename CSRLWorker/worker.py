#!/usr/bin/env python3
"""
worker.py - Standalone distributed match worker for CSRL Shatranj rating lists.

Features:
- Pulls deterministic opening-pair batches from /csrl/api/work/claim/
- Supports both UCI and XBoard/CECP Shatranj engines via fastshatranj (--fastshatranj, recommended)
  or cutechess-cli (-variant shatranj)
- Auto-downloads & SHA-256-verifies engine archives, NNUE files, and EPD books (or resolves
  local engine binaries via --local-engines JSON map for quick setup on personal machines)
- Saves full PGNs locally on the worker machine (so PythonAnywhere Free stays tiny)
- Optional reference-engine benchmark for hardware-scaled clocks
- Optional --auto-recalc to run Ordo locally and publish updated ratings back to the server
"""

import argparse
import contextlib
import hashlib
import json
import os
import platform
import re
import shlex
import shutil
import socket
import stat
import subprocess
import sys
import tempfile
import threading
import time
import zipfile

import requests

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_RECIPES_PATH = os.path.join(SCRIPT_DIR, 'recipes.json')
DEFAULT_FASTSHATRANJ_REPO = 'https://github.com/sscg13/fastchess'
DEFAULT_FASTSHATRANJ_REF = 'shatranj'
DEFAULT_SOURCES_REPO = 'https://github.com/sscg13/OpenBench'
DEFAULT_SOURCES_REF = 'shatranj-new'
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)

import recalc  # noqa: E402

TAG_RE = re.compile(r'^\[(\w+)\s+"(.*)"\]\s*$')
BENCH_NPS_RE = re.compile(r'Nodes/second\s*:\s*(\d+)', re.IGNORECASE)
VALID_RESULTS = {'1-0', '0-1', '1/2-1/2'}
RUNNER_WARNING_PREFIXES = ('Warning;', 'Warning:')
RUNNER_WARNING_CONT_PREFIXES = ('Info; ', 'Infos; ', 'Position; ', 'Moves; ')


def _run_match_runner(cmd, show_warnings=False):
    """Run fastshatranj/cutechess, suppressing noisy fastchess warning blocks by default."""
    if show_warnings:
        proc = subprocess.run(cmd)
        return proc.returncode, 0, []

    proc = subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        errors='replace',
        bufsize=1,
    )
    warning_count = 0
    recent_warnings = []
    try:
        assert proc.stdout is not None
        for raw_line in proc.stdout:
            stripped = raw_line.lstrip()
            if stripped.startswith(RUNNER_WARNING_PREFIXES):
                warning_count += 1
                recent_warnings.append(stripped.rstrip('\r\n')[:300])
                if len(recent_warnings) > 10:
                    recent_warnings.pop(0)
                continue
            if stripped.startswith(RUNNER_WARNING_CONT_PREFIXES):
                continue
            sys.stdout.write(raw_line)
            sys.stdout.flush()
    except BaseException:
        proc.terminate()
        try:
            proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            proc.kill()
        raise
    return proc.wait(), warning_count, recent_warnings


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, 'rb') as fh:
        for chunk in iter(lambda: fh.read(65536), b''):
            h.update(chunk)
    return h.hexdigest()


def download_file(url, dest_path, expected_sha256='', timeout=120):
    os.makedirs(os.path.dirname(dest_path), exist_ok=True)
    if os.path.isfile(dest_path):
        if not expected_sha256 or sha256_file(dest_path).lower() == expected_sha256.lower():
            return dest_path

    tmp_path = f'{dest_path}.{os.getpid()}.part'
    print(f'[cache] Downloading {url}')
    try:
        with requests.get(url, stream=True, timeout=timeout) as resp:
            resp.raise_for_status()
            with open(tmp_path, 'wb') as fh:
                for chunk in resp.iter_content(chunk_size=65536):
                    if chunk:
                        fh.write(chunk)

        if expected_sha256:
            actual = sha256_file(tmp_path)
            if actual.lower() != expected_sha256.lower():
                raise RuntimeError(f'SHA-256 mismatch for {url}: expected {expected_sha256}, got {actual}')

        os.replace(tmp_path, dest_path)
    except Exception:
        if os.path.isfile(tmp_path):
            try:
                os.remove(tmp_path)
            except OSError:
                pass
        raise
    return dest_path


@contextlib.contextmanager
def _file_lock(lock_path):
    """Cross-process exclusive advisory lock so parallel workers can share cache/."""
    os.makedirs(os.path.dirname(lock_path), exist_ok=True)
    with open(lock_path, 'a+b') as fh:
        if platform.system().lower() == 'windows':
            import msvcrt
            while True:
                try:
                    fh.seek(0)
                    msvcrt.locking(fh.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError:
                    time.sleep(0.2)
            try:
                yield
            finally:
                fh.seek(0)
                try:
                    msvcrt.locking(fh.fileno(), msvcrt.LK_UNLCK, 1)
                except OSError:
                    pass
        else:
            import fcntl
            fcntl.flock(fh.fileno(), fcntl.LOCK_EX)
            try:
                yield
            finally:
                fcntl.flock(fh.fileno(), fcntl.LOCK_UN)


def ensure_executable(path):
    if platform.system() != 'Windows' and os.path.isfile(path):
        st = os.stat(path)
        os.chmod(path, st.st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)


def find_make_binary():
    for candidate in ('make', 'mingw32-make'):
        found = shutil.which(candidate)
        if found:
            return found
    raise RuntimeError('Unable to find `make` (or `mingw32-make`) on PATH for auto-building')


def _run_checked(cmd, cwd=None, label='command'):
    proc = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    if proc.returncode != 0:
        detail = (proc.stderr or proc.stdout or '').strip()
        if len(detail) > 1500:
            detail = detail[-1500:]
        raise RuntimeError(f'{label} failed (exit {proc.returncode}): {detail}')
    return proc


def _git_sync_branch(repo_url, ref, dest_dir, sparse_subpath='', allow_offline=True):
    """Clone or shallow-update `dest_dir` to `repo_url`@`ref`. Returns True if HEAD changed."""
    git_dir = os.path.join(dest_dir, '.git')
    if not os.path.isdir(git_dir):
        os.makedirs(os.path.dirname(dest_dir), exist_ok=True)
        if sparse_subpath:
            _run_checked(
                ['git', 'clone', '--no-checkout', '--depth', '1', '--branch', ref, repo_url, dest_dir],
                label=f'git clone {repo_url}',
            )
            _run_checked(['git', '-C', dest_dir, 'config', 'core.sparseCheckout', 'true'], label='git sparse config')
            sparse_file = os.path.join(git_dir, 'info', 'sparse-checkout')
            os.makedirs(os.path.dirname(sparse_file), exist_ok=True)
            with open(sparse_file, 'w', encoding='utf-8', newline='\n') as fh:
                fh.write(f'/{sparse_subpath.strip("/")}/\n')
            _run_checked(['git', '-C', dest_dir, 'checkout', ref], label=f'git checkout {ref}')
        else:
            _run_checked(
                ['git', 'clone', '--depth', '1', '--branch', ref, repo_url, dest_dir],
                label=f'git clone {repo_url}',
            )
        return True

    before = _run_checked(['git', '-C', dest_dir, 'rev-parse', 'HEAD'], label='git rev-parse').stdout.strip()
    try:
        _run_checked(['git', '-C', dest_dir, 'fetch', '--depth', '1', 'origin', ref], label=f'git fetch {ref}')
    except RuntimeError as exc:
        if allow_offline:
            print(f'[git] warning: could not check {repo_url} ({exc}); using cached checkout')
            return False
        raise
    target = _run_checked(['git', '-C', dest_dir, 'rev-parse', 'FETCH_HEAD'], label='git FETCH_HEAD').stdout.strip()
    if target == before:
        return False
    _run_checked(['git', '-C', dest_dir, 'reset', '--hard', target], label='git reset')
    return True


def _source_stamp(src_dir):
    """Return a compact fingerprint for `src_dir` so edits/updates trigger clean rebuilds."""
    git_top = subprocess.run(
        ['git', '-C', src_dir, 'rev-parse', 'HEAD'],
        capture_output=True, text=True,
    )
    dirty = subprocess.run(
        ['git', '-C', src_dir, 'status', '--porcelain', '--', '.'],
        capture_output=True, text=True,
    )
    if git_top.returncode == 0 and dirty.returncode == 0 and not dirty.stdout.strip():
        return f'git:{git_top.stdout.strip()}'

    max_mtime = 0
    file_count = 0
    for root, dirs, files in os.walk(src_dir):
        dirs[:] = [d for d in dirs if d not in ('obj', 'bin', '.git', '__pycache__')]
        for fn in files:
            file_count += 1
            try:
                mt = int(os.path.getmtime(os.path.join(root, fn)) * 1000)
                if mt > max_mtime:
                    max_mtime = mt
            except OSError:
                pass
    return f'fs:{file_count}:{max_mtime}'


def measure_reference_bench(ref_engine_path):
    """Run a quick Fairy-Stockfish Shatranj bench to calibrate worker CPU speed."""
    if not ref_engine_path:
        return 0
    cmd = [ref_engine_path, 'bench', '16', '1', '12', 'default', 'depth', 'shatranj']
    print(f'[bench] Running reference benchmark: {" ".join(cmd)}')
    proc = subprocess.run(cmd, capture_output=True, text=True, timeout=180)
    combined = (proc.stdout or '') + '\n' + (proc.stderr or '')
    m = BENCH_NPS_RE.search(combined)
    if not m:
        print('[bench] Warning: could not parse Nodes/second from reference bench output.')
        return 0
    nps = int(m.group(1))
    print(f'[bench] Reference NPS = {nps}')
    return nps


def parse_pgn_games(pgn_path):
    """Yield dicts of (headers, raw_pgn, ply_count) for every game in a PGN file."""
    if not os.path.isfile(pgn_path):
        return
    headers = {}
    lines = []
    move_lines = []
    in_moves = False

    def emit():
        raw = '\n'.join(lines).strip()
        ply_str = headers.get('PlyCount')
        if ply_str and ply_str.isdigit():
            plies = int(ply_str)
        else:
            # Strip comments and count SAN tokens excluding move numbers & result
            move_text = re.sub(r'\{[^}]*\}', ' ', ' '.join(move_lines))
            tokens = [
                t for t in move_text.split()
                if not re.match(r'^\d+\.+$', t) and t not in ('1-0', '0-1', '1/2-1/2', '*')
            ]
            plies = len(tokens)
        return {'headers': dict(headers), 'pgn': raw, 'ply_count': plies}

    with open(pgn_path, encoding='utf-8', errors='replace') as fh:
        for raw_line in fh:
            line = raw_line.strip()
            if not line:
                if headers and in_moves:
                    yield emit()
                    headers = {}
                    lines = []
                    move_lines = []
                    in_moves = False
                elif headers:
                    in_moves = True
                    lines.append('')
                continue
            m = TAG_RE.match(line)
            if m and not in_moves:
                headers[m.group(1)] = m.group(2)
                lines.append(line)
            else:
                if headers:
                    in_moves = True
                    lines.append(line)
                    move_lines.append(line)
        if headers:
            yield emit()


class CSRLWorker:
    def __init__(self, args):
        self.server = args.server.rstrip('/')
        self.token = args.token
        self.name = args.name or socket.gethostname()
        self.platform = 'windows' if platform.system().lower() == 'windows' else 'linux'
        self.arch = platform.machine().lower()
        self.concurrency = max(1, int(args.concurrency))
        self.explicit_cutechess = args.cutechess or ''
        self.explicit_fastshatranj = args.fastshatranj or ''
        self.fastshatranj_repo = args.fastshatranj_repo
        self.fastshatranj_ref = args.fastshatranj_ref
        self.no_runner_update = bool(args.no_runner_update)
        self.sources_dir_arg = args.sources_dir or ''
        self.sources_repo = args.sources_repo
        self.sources_ref = args.sources_ref
        self.no_sources_update = bool(args.no_sources_update)
        self.show_runner_warnings = bool(args.show_runner_warnings)
        self.cutechess = self.explicit_cutechess
        self.fastshatranj = self.explicit_fastshatranj
        self._last_runner_sync = 0.0
        self._last_sources_sync = 0.0
        self.rating_list_filter = args.list_slug or ''
        self.max_pairs = args.max_pairs
        self.poll_interval = max(5, int(args.poll_interval))
        self.cache_dir = os.path.abspath(args.cache_dir)
        self.pgn_dir = os.path.abspath(args.pgn_dir)
        self.recipes = {}
        recipes_path = args.recipes
        if recipes_path and os.path.isfile(recipes_path):
            with open(recipes_path, encoding='utf-8') as fh:
                self.recipes = json.load(fh)
        self.local_engines = {}
        if args.local_engines:
            with open(args.local_engines, encoding='utf-8') as fh:
                self.local_engines = json.load(fh)
        self.ordo_bin = args.ordo or ''
        self.auto_recalc = bool(args.auto_recalc and args.ordo)
        self.recalc_sims = args.recalc_sims
        self.recalc_cpus = args.recalc_cpus
        self.recalc_interval = max(60, int(args.recalc_interval))
        self.last_recalc_by_list = {}
        self.bench_nps = args.bench_nps or measure_reference_bench(args.bench_engine)
        self.session = requests.Session()
        self.session.headers.update({'Authorization': f'Bearer {self.token}'})

    @property
    def supported_protocols(self):
        return ['uci', 'xboard']

    def _api_post(self, path, payload, timeout=60):
        resp = self.session.post(f'{self.server}{path}', json=payload, timeout=timeout)
        resp.raise_for_status()
        return resp.json()

    def _cache_lock(self, key):
        safe = re.sub(r'[^a-zA-Z0-9._-]+', '_', key)
        return _file_lock(os.path.join(self.cache_dir, 'locks', f'{safe}.lock'))

    def ensure_fastshatranj(self, force_sync=False):
        """Auto-clone/update `fastchess` (`shatranj` branch) and build `fastshatranj`."""
        repo_dir = os.path.join(self.cache_dir, 'fastchess')
        app_dir = os.path.join(repo_dir, 'app')
        candidates = ['fastshatranj.exe', 'fastshatranj'] if self.platform == 'windows' else ['fastshatranj']
        bin_path = next((os.path.join(app_dir, c) for c in candidates if os.path.isfile(os.path.join(app_dir, c))), None)

        now = time.time()
        should_sync = force_sync or (not bin_path) or (
            not self.no_runner_update and (now - self._last_runner_sync) >= 3600
        )
        if should_sync:
            with self._cache_lock('runner_fastshatranj'):
                bin_path = next(
                    (os.path.join(app_dir, c) for c in candidates if os.path.isfile(os.path.join(app_dir, c))),
                    None,
                )
                updated = False
                if force_sync or (not bin_path) or not self.no_runner_update:
                    if not (bin_path and self.no_runner_update):
                        print(f'[runner] Checking {self.fastshatranj_repo}@{self.fastshatranj_ref}...')
                        updated = _git_sync_branch(
                            self.fastshatranj_repo,
                            self.fastshatranj_ref,
                            repo_dir,
                            allow_offline=bool(bin_path),
                        )
                        self._last_runner_sync = time.time()
                        bin_path = next(
                            (os.path.join(app_dir, c) for c in candidates if os.path.isfile(os.path.join(app_dir, c))),
                            None,
                        )

                if updated or not bin_path:
                    make_bin = find_make_binary()
                    jobs = max(1, min(os.cpu_count() or 2, 8))
                    if updated and os.path.isdir(app_dir):
                        subprocess.run([make_bin, '-C', app_dir, 'clean'], capture_output=True)
                    print(f'[runner] Building fastshatranj (-j{jobs}) in {app_dir}...')
                    _run_checked([make_bin, '-C', app_dir, f'-j{jobs}', 'fastshatranj'], label='build fastshatranj')
                    bin_path = next(
                        (os.path.join(app_dir, c) for c in candidates if os.path.isfile(os.path.join(app_dir, c))),
                        None,
                    )
                    if not bin_path:
                        raise RuntimeError(f'fastshatranj build succeeded but binary was not found in {app_dir}')
                ensure_executable(bin_path)

        ensure_executable(bin_path)
        ver = _run_checked([bin_path, '-v'], label='fastshatranj -v').stdout.strip().splitlines()[0]
        print(f'[runner] Ready: {bin_path} ({ver})')
        return bin_path

    def ensure_runner(self):
        if self.explicit_cutechess and not self.explicit_fastshatranj:
            self.cutechess = self.explicit_cutechess
            self.fastshatranj = ''
            return self.cutechess
        if self.explicit_fastshatranj:
            self.fastshatranj = os.path.abspath(self.explicit_fastshatranj)
            ensure_executable(self.fastshatranj)
            return self.fastshatranj
        self.fastshatranj = self.ensure_fastshatranj()
        return self.fastshatranj

    def ensure_sources_dir(self):
        if self.sources_dir_arg:
            return os.path.abspath(self.sources_dir_arg)

        local_repo_sources = os.path.join(REPO_ROOT, 'CSRL', 'Sources')
        if os.path.isdir(local_repo_sources):
            return local_repo_sources

        sparse_repo = os.path.join(self.cache_dir, 'openbench_sources')
        sparse_sources = os.path.join(sparse_repo, 'CSRL', 'Sources')
        now = time.time()
        if not os.path.isdir(sparse_sources) or (not self.no_sources_update and (now - self._last_sources_sync) >= 3600):
            with self._cache_lock('openbench_sources'):
                if not os.path.isdir(sparse_sources) or (
                    not self.no_sources_update and (time.time() - self._last_sources_sync) >= 3600
                ):
                    print(f'[sources] Syncing CSRL/Sources from {self.sources_repo}@{self.sources_ref}...')
                    _git_sync_branch(
                        self.sources_repo,
                        self.sources_ref,
                        sparse_repo,
                        sparse_subpath='CSRL/Sources',
                        allow_offline=os.path.isdir(sparse_sources),
                    )
                    self._last_sources_sync = time.time()
        return sparse_sources

    def build_from_source(self, eng_info, recipe):
        slug = eng_info['slug']
        name = eng_info['name']
        allowed_platforms = recipe.get('platforms') or []
        if allowed_platforms and self.platform not in [p.lower() for p in allowed_platforms]:
            raise RuntimeError(f'Engine "{name}" source recipe only supports {allowed_platforms}, not {self.platform}')

        sources_dir = self.ensure_sources_dir()
        src_dir = os.path.join(sources_dir, recipe['source_dir'])
        if not os.path.isdir(src_dir):
            raise RuntimeError(f'Source directory missing for {name}: {src_dir}')

        eng_dir = os.path.join(self.cache_dir, 'engines', slug)
        os.makedirs(eng_dir, exist_ok=True)
        out_name = f'{slug}.exe' if self.platform == 'windows' else slug
        out_bin = os.path.join(eng_dir, out_name)
        stamp_path = os.path.join(eng_dir, '.build_stamp.json')

        if recipe.get('shared_binary_from'):
            base_slug = recipe['shared_binary_from']
            base_recipe = self.recipes.get(base_slug)
            if not base_recipe:
                raise RuntimeError(
                    f'Engine "{name}" references missing shared_binary_from recipe "{base_slug}"'
                )
            base_bin, _ = self.build_from_source({'slug': base_slug, 'name': base_slug}, base_recipe)
            with self._cache_lock(f'engine_{slug}'):
                self._copy_recipe_files(recipe, src_dir, eng_dir)
                self._download_companion_files(eng_info, eng_dir)
            return base_bin, eng_dir

        with self._cache_lock(f'engine_{slug}'):
            stamp = _source_stamp(src_dir)
            cached_ok = os.path.isfile(out_bin) and os.path.isfile(stamp_path)
            if cached_ok:
                try:
                    with open(stamp_path, encoding='utf-8') as fh:
                        prev = json.load(fh)
                    if prev.get('stamp') == stamp and prev.get('platform') == self.platform:
                        ensure_executable(out_bin)
                        self._copy_recipe_files(recipe, src_dir, eng_dir, only_missing=True)
                        self._download_companion_files(eng_info, eng_dir)
                        return out_bin, eng_dir
                except (OSError, ValueError):
                    pass

            make_bin = find_make_binary()
            make_cwd = os.path.join(src_dir, recipe.get('make_dir', '.'))
            jobs = max(1, min(os.cpu_count() or 2, 8))
            cmd = [make_bin, '-C', make_cwd, f'-j{jobs}']
            cmd.extend(recipe.get('make_targets') or [])
            for k, v in (recipe.get('make_vars') or {}).items():
                cmd.append(f'{k}={v}')
            if recipe.get('exe_var'):
                cmd.append(f'{recipe["exe_var"]}={out_bin.replace(chr(92), "/")}')
            if recipe.get('objdir_var'):
                obj_dir = os.path.join(self.cache_dir, 'obj', slug)
                os.makedirs(obj_dir, exist_ok=True)
                cmd.append(f'{recipe["objdir_var"]}={obj_dir.replace(chr(92), "/")}')

            in_tree = bool(recipe.get('clean_after') or recipe.get('built_rel_path'))
            src_lock = (
                _file_lock(os.path.join(tempfile.gettempdir(), f'csrl_src_{recipe["source_dir"]}.lock'))
                if in_tree
                else contextlib.nullcontext()
            )
            print(f'[build] Compiling {name} from {recipe["source_dir"]}...')
            with src_lock:
                try:
                    _run_checked(cmd, label=f'build {name}')
                    if recipe.get('built_rel_path'):
                        built_name = recipe['built_rel_path']
                        candidates = [built_name + '.exe', built_name] if self.platform == 'windows' else [built_name]
                        built_src = next(
                            (os.path.join(make_cwd, c) for c in candidates if os.path.isfile(os.path.join(make_cwd, c))),
                            None,
                        )
                        if not built_src:
                            raise RuntimeError(f'Expected built binary {built_name} not found in {make_cwd}')
                        shutil.copy2(built_src, out_bin)
                finally:
                    if in_tree:
                        subprocess.run([make_bin, '-C', make_cwd, 'clean'], capture_output=True)

            if not os.path.isfile(out_bin):
                raise RuntimeError(f'Build of {name} did not produce {out_bin}')

            self._copy_recipe_files(recipe, src_dir, eng_dir)

            ensure_executable(out_bin)
            self._download_companion_files(eng_info, eng_dir)

            with open(stamp_path, 'w', encoding='utf-8') as fh:
                json.dump({'stamp': stamp, 'platform': self.platform, 'source_dir': recipe['source_dir']}, fh)

            return out_bin, eng_dir

    def _copy_recipe_files(self, recipe, src_dir, eng_dir, only_missing=False):
        for item in recipe.get('copy_files') or []:
            src_file = os.path.join(src_dir, item['src'])
            dst_file = os.path.join(eng_dir, item.get('dst') or os.path.basename(item['src']))
            if only_missing and os.path.isfile(dst_file):
                continue
            if os.path.isfile(src_file):
                if os.path.isfile(dst_file):
                    try:
                        s_st, d_st = os.stat(src_file), os.stat(dst_file)
                        if s_st.st_size == d_st.st_size and int(s_st.st_mtime) == int(d_st.st_mtime):
                            continue
                    except OSError:
                        pass
                os.makedirs(os.path.dirname(dst_file), exist_ok=True)
                shutil.copy2(src_file, dst_file)
            elif item.get('required'):
                raise RuntimeError(f'Required companion file missing: {src_file}')

    def _download_companion_files(self, eng_info, eng_dir):
        for fspec in eng_info.get('files') or []:
            furl = fspec.get('url')
            if not furl:
                continue
            target_name = fspec.get('name') or os.path.basename(furl.split('?')[0])
            download_file(furl, os.path.join(eng_dir, target_name), expected_sha256=fspec.get('sha256', ''))

    def register(self):
        self.ensure_runner()
        runner_label = 'fastshatranj' if self.fastshatranj else 'cutechess'
        res = self._api_post('/csrl/api/worker/register/', {
            'worker_name': self.name,
            'platform': self.platform,
            'arch': self.arch,
            'concurrency': self.concurrency,
            'bench_nps': self.bench_nps,
            'runner': runner_label,
        })
        print(f'[worker] Registered as {res["worker_name"]} ({self.platform}/{self.arch}, concurrency={self.concurrency})')

    def ensure_book(self, rl_info):
        book_name = rl_info['book_name']
        book_url = rl_info.get('book_url') or ''
        book_sha = rl_info.get('book_sha256') or ''
        books_dir = os.path.join(self.cache_dir, 'books')
        os.makedirs(books_dir, exist_ok=True)
        epd_path = os.path.join(books_dir, book_name)
        with self._cache_lock(f'book_{book_name}'):
            if os.path.isfile(epd_path):
                return epd_path
            if not book_url:
                raise RuntimeError(f'Opening book {book_name} not found locally and no book_url configured')

            filename = os.path.basename(book_url.split('?')[0]) or book_name
            dl_path = os.path.join(books_dir, filename)
            download_file(book_url, dl_path, expected_sha256=book_sha)

            if dl_path.lower().endswith('.zip'):
                with zipfile.ZipFile(dl_path, 'r') as zf:
                    zf.extractall(books_dir)
                if not os.path.isfile(epd_path):
                    # Find any extracted .epd file
                    for root, _, files in os.walk(books_dir):
                        for fn in files:
                            if fn.lower().endswith('.epd'):
                                return os.path.join(root, fn)
                    raise RuntimeError(f'Zip {dl_path} did not contain {book_name}')
            return epd_path

    def ensure_engine(self, eng_info):
        """Return (exe_path, work_dir) for an engine, resolving local overrides or cached downloads."""
        slug = eng_info['slug']
        name = eng_info['name']

        # 1) Check local_engines.json override (keyed by slug or exact engine name)
        override = self.local_engines.get(slug) or self.local_engines.get(name)
        if override:
            if isinstance(override, str):
                exe_path = os.path.abspath(override)
                return exe_path, os.path.dirname(exe_path)
            exe_path = os.path.abspath(override['exe'])
            work_dir = os.path.abspath(override.get('dir') or os.path.dirname(exe_path))
            return exe_path, work_dir

        # 2) Build from CSRL/Sources when a source recipe exists and no remote artifact overrides it
        artifact = eng_info.get('artifact') or {}
        url = artifact.get('url')
        if not url:
            recipe = self.recipes.get(slug) or self.recipes.get(name)
            if recipe:
                return self.build_from_source(eng_info, recipe)
            raise RuntimeError(
                f'Engine "{name}" ({slug}) has no artifact URL for {self.platform}, '
                f'no source recipe in recipes.json, and no --local-engines override'
            )

        eng_dir = os.path.join(self.cache_dir, 'engines', slug)
        with self._cache_lock(f'engine_{slug}'):
            os.makedirs(eng_dir, exist_ok=True)
            fname = os.path.basename(url.split('?')[0]) or f'{slug}.bin'
            dl_path = os.path.join(eng_dir, fname)
            download_file(url, dl_path, expected_sha256=artifact.get('sha256', ''))

            if dl_path.lower().endswith('.zip'):
                marker = dl_path + '.extracted'
                if not os.path.isfile(marker):
                    with zipfile.ZipFile(dl_path, 'r') as zf:
                        zf.extractall(eng_dir)
                    open(marker, 'w').close()
                exe_rel = artifact.get('exe')
                if not exe_rel:
                    raise RuntimeError(f'Zip artifact for {name} must specify "exe" relative path')
                exe_path = os.path.join(eng_dir, exe_rel)
            else:
                exe_path = dl_path

            ensure_executable(exe_path)

            # Download any companion files (e.g. NNUE networks)
            self._download_companion_files(eng_info, eng_dir)

            return exe_path, eng_dir

    def build_engine_args(self, eng_info, exe_path, work_dir, hash_mb, threads, use_fastshatranj=False):
        args = [
            f'name={eng_info["name"]}',
            f'cmd={exe_path}',
            f'dir={work_dir}',
            f'proto={eng_info["protocol"]}',
        ]
        if eng_info.get('extra_args'):
            if use_fastshatranj:
                args.append(f'args={eng_info["extra_args"]}')
            else:
                for tok in shlex.split(eng_info['extra_args']):
                    args.append(f'arg={tok}')

        opts = dict(eng_info.get('options') or {})
        opts.setdefault('Hash', hash_mb)
        opts.setdefault('Threads', threads)
        for k, v in opts.items():
            if isinstance(v, bool):
                v = 'true' if v else 'false'
            args.append(f'option.{k}={v}')
        return args

    def run_batch(self, work):
        batch_id = work['batch_id']
        rl = work['rating_list']
        eng_a = work['engine_a']
        eng_b = work['engine_b']
        start_pair = work['start_pair_idx']
        pair_count = work['pair_count']
        book_offset = work['book_offset']

        print(
            f'[batch #{batch_id}] {eng_a["name"]} vs {eng_b["name"]} '
            f'| pairs {start_pair}..{start_pair + pair_count - 1} '
            f'| tc={rl["scaled_time_control"]} (scale={rl["clock_scale"]})'
        )

        book_path = self.ensure_book(rl)
        self.ensure_runner()
        exe_a, dir_a = self.ensure_engine(eng_a)
        exe_b, dir_b = self.ensure_engine(eng_b)

        with open(book_path, encoding='utf-8', errors='replace') as fh:
            book_lines = [ln.strip() for ln in fh if ln.strip()]
        if not book_lines:
            raise RuntimeError(f'Opening book {book_path} is empty')

        use_fastshatranj = bool(self.fastshatranj)
        runner_bin = self.fastshatranj if use_fastshatranj else self.cutechess
        if not runner_bin:
            raise RuntimeError('No match runner configured (--fastshatranj or --cutechess)')

        stop_hb = threading.Event()

        def heartbeat_loop():
            while not stop_hb.wait(120):
                try:
                    self._api_post('/csrl/api/work/heartbeat/', {
                        'worker_name': self.name,
                        'batch_id': batch_id,
                        'platform': self.platform,
                        'concurrency': self.concurrency,
                    }, timeout=30)
                except Exception as exc:
                    print(f'[heartbeat] warning: {exc}')

        hb_thread = threading.Thread(target=heartbeat_loop, daemon=True)
        hb_thread.start()

        try:
            with tempfile.TemporaryDirectory(prefix=f'csrl_b{batch_id}_') as tmp:
                slice_epd = os.path.join(tmp, 'openings.epd')
                out_pgn = os.path.join(tmp, 'games.pgn')

                with open(slice_epd, 'w', encoding='utf-8') as fh:
                    for offset in range(pair_count):
                        idx = (book_offset + start_pair + offset) % len(book_lines)
                        fh.write(book_lines[idx] + '\n')

                cmd = [runner_bin, '-variant', 'shatranj']

                cmd.append('-engine')
                cmd.extend(self.build_engine_args(eng_a, exe_a, dir_a, rl['hash_mb'], rl['threads'], use_fastshatranj))
                cmd.append('-engine')
                cmd.extend(self.build_engine_args(eng_b, exe_b, dir_b, rl['hash_mb'], rl['threads'], use_fastshatranj))

                cmd.extend([
                    '-each', f'tc={rl["scaled_time_control"]}',
                    '-openings', f'file={slice_epd}', 'format=epd', 'order=sequential',
                    '-repeat',
                    '-games', '2',
                    '-rounds', str(pair_count),
                    '-concurrency', str(self.concurrency),
                    '-pgnout', f'file={out_pgn}' if use_fastshatranj else out_pgn,
                    '-recover',
                ])

                adj = rl.get('adjudication') or {}
                if adj.get('draw_movecount') and adj.get('draw_score') is not None:
                    cmd.extend([
                        '-draw',
                        f'movenumber={adj.get("draw_movenumber", 40)}',
                        f'movecount={adj["draw_movecount"]}',
                        f'score={adj["draw_score"]}',
                    ])
                if adj.get('resign_movecount') and adj.get('resign_score'):
                    cmd.extend([
                        '-resign',
                        f'movecount={adj["resign_movecount"]}',
                        f'score={adj["resign_score"]}',
                    ])

                returncode, suppressed_warnings, recent_warnings = _run_match_runner(
                    cmd, show_warnings=self.show_runner_warnings
                )
                if suppressed_warnings:
                    print(f'[batch #{batch_id}] Suppressed {suppressed_warnings} runner warning(s)')
                if returncode != 0:
                    if recent_warnings:
                        print(f'[batch #{batch_id}] Last runner warning(s):')
                        for w in recent_warnings:
                            print(f'  {w}')
                    raise RuntimeError(f'Match runner exited with code {returncode}')

                # Archive full PGNs locally on the worker machine (zero PythonAnywhere disk used)
                archive_dir = os.path.join(self.pgn_dir, rl['slug'])
                os.makedirs(archive_dir, exist_ok=True)
                archive_path = os.path.join(archive_dir, f'matchup_{work["matchup_id"]}.pgn')
                if os.path.isfile(out_pgn):
                    with open(out_pgn, encoding='utf-8', errors='replace') as src, \
                            open(archive_path, 'a', encoding='utf-8') as dst:
                        dst.write(src.read())
                        dst.write('\n')

                name_to_id = {
                    eng_a['name']: eng_a['id'],
                    eng_b['name']: eng_b['id'],
                }
                games_out = []
                pair_game_counts = {}
                for idx, parsed in enumerate(parse_pgn_games(out_pgn)):
                    hdr = parsed['headers']
                    res = (hdr.get('Result') or '').strip()
                    w_name = (hdr.get('White') or '').strip()
                    b_name = (hdr.get('Black') or '').strip()
                    if res not in VALID_RESULTS or w_name not in name_to_id or b_name not in name_to_id:
                        continue
                    round_str = (hdr.get('Round') or '').strip().split('.')[0]
                    if round_str.isdigit() and 1 <= int(round_str) <= pair_count:
                        pair_offset = int(round_str) - 1
                        game_in_pair = pair_game_counts.get(pair_offset, 0)
                        pair_game_counts[pair_offset] = game_in_pair + 1
                    else:
                        pair_offset = idx // 2
                        game_in_pair = idx % 2
                    games_out.append({
                        'pair_idx': start_pair + pair_offset,
                        'game_in_pair': game_in_pair,
                        'white_id': name_to_id[w_name],
                        'black_id': name_to_id[b_name],
                        'result': res,
                        'termination': hdr.get('Termination', ''),
                        'ply_count': parsed['ply_count'],
                        'pgn': parsed['pgn'],
                    })

                expected_games = pair_count * 2
                if len(games_out) < expected_games:
                    if recent_warnings:
                        print(f'[batch #{batch_id}] Last runner warning(s):')
                        for w in recent_warnings:
                            print(f'  {w}')
                    raise RuntimeError(
                        f'Expected {expected_games} completed games in {out_pgn}, found {len(games_out)}'
                    )

                sub = self._api_post('/csrl/api/work/submit/', {
                    'worker_name': self.name,
                    'platform': self.platform,
                    'concurrency': self.concurrency,
                    'batch_id': batch_id,
                    'games': games_out,
                })
                print(
                    f'[batch #{batch_id}] Submitted {sub["games_saved"]} games '
                    f'({sub["matchup_completed_pairs"]}/{sub["matchup_target_pairs"]} pairs, '
                    f'status={sub["matchup_status"]})'
                )

                if self.auto_recalc:
                    now_ts = time.time()
                    last_ts = self.last_recalc_by_list.get(rl['slug'], 0)
                    if sub['matchup_status'] == 'finished' or (now_ts - last_ts) >= self.recalc_interval:
                        try:
                            recalc.recalc_and_publish(
                                server=self.server,
                                token=self.token,
                                list_slug=rl['slug'],
                                ordo_bin=self.ordo_bin,
                                sims=self.recalc_sims,
                                cpus=self.recalc_cpus,
                            )
                            self.last_recalc_by_list[rl['slug']] = time.time()
                        except Exception as exc:
                            print(f'[recalc] warning: {exc}')
        finally:
            stop_hb.set()

    def run_forever(self, once=False):
        self.register()
        while True:
            try:
                resp = self._api_post('/csrl/api/work/claim/', {
                    'worker_name': self.name,
                    'platform': self.platform,
                    'arch': self.arch,
                    'concurrency': self.concurrency,
                    'bench_nps': self.bench_nps,
                    'protocols': self.supported_protocols,
                    'rating_list': self.rating_list_filter,
                    'max_pairs': self.max_pairs,
                })
                work = resp.get('work')
                if not work:
                    if once:
                        print('[worker] No work available; exiting (--once).')
                        return
                    time.sleep(self.poll_interval)
                    continue
                self.run_batch(work)
                if once:
                    return
            except KeyboardInterrupt:
                print('\n[worker] Stopping cleanly.')
                return
            except Exception as exc:
                print(f'[worker] Error: {exc}')
                if once:
                    raise
                time.sleep(self.poll_interval)


def main():
    ap = argparse.ArgumentParser(description='CSRL Distributed Shatranj Worker')
    ap.add_argument('--server', required=True, help='Server URL, e.g. https://user.pythonanywhere.com')
    ap.add_argument('--token', default=os.environ.get('CSRL_WORKER_TOKEN', ''), help='CSRL_WORKER_TOKEN')
    ap.add_argument('--name', default='', help='Worker display name (defaults to hostname)')
    ap.add_argument('--concurrency', type=int, default=1, help='Parallel games per batch')
    ap.add_argument('--cutechess', default='', help='Use cutechess-cli at this path instead of auto-building fastshatranj')
    ap.add_argument('--fastshatranj', default='', help='Use an existing fastshatranj binary instead of auto-building from git')
    ap.add_argument('--fastshatranj-repo', default=DEFAULT_FASTSHATRANJ_REPO, help='Git URL for auto-building fastshatranj')
    ap.add_argument('--fastshatranj-ref', default=DEFAULT_FASTSHATRANJ_REF, help='Git branch/ref for auto-building fastshatranj')
    ap.add_argument('--no-runner-update', action='store_true', help='Skip git fetch updates if cached fastshatranj already exists')
    ap.add_argument('--show-runner-warnings', action='store_true', help='Show raw fastchess/fastshatranj warning lines in worker logs')
    ap.add_argument('--sources-dir', default='', help='Path to CSRL/Sources (auto-detected or sparse-cloned if omitted)')
    ap.add_argument('--sources-repo', default=DEFAULT_SOURCES_REPO, help='Git URL for sparse-cloning CSRL/Sources when missing locally')
    ap.add_argument('--sources-ref', default=DEFAULT_SOURCES_REF, help='Git branch/ref for CSRL/Sources')
    ap.add_argument('--no-sources-update', action='store_true', help='Skip git fetch updates on cached sparse CSRL/Sources')
    ap.add_argument('--recipes', default=DEFAULT_RECIPES_PATH, help='JSON build recipe table for CSRL/Sources engines')
    ap.add_argument('--local-engines', default='', help='Optional JSON file mapping engine slug/name -> local exe path')
    ap.add_argument('--list', dest='list_slug', default='', help='Only claim work for a specific RatingList slug')
    ap.add_argument('--max-pairs', type=int, default=None, help='Cap opening pairs claimed per batch')
    ap.add_argument('--bench-engine', default='', help='Optional Fairy-Stockfish path for reference bench scaling')
    ap.add_argument('--bench-nps', type=int, default=0, help='Override reference bench NPS directly')
    ap.add_argument('--cache-dir', default=os.path.join(SCRIPT_DIR, 'cache'), help='Local cache directory')
    ap.add_argument('--pgn-dir', default=os.path.join(SCRIPT_DIR, 'pgns'), help='Local full-PGN archive directory')
    ap.add_argument('--poll-interval', type=int, default=30, help='Seconds between polls when queue is empty')
    ap.add_argument('--once', action='store_true', help='Claim and run at most one batch then exit')
    ap.add_argument('--auto-recalc', action='store_true', help='Run local Ordo and publish ratings after batches')
    ap.add_argument('--ordo', default='', help='Path to local ordo binary (used with --auto-recalc)')
    ap.add_argument('--recalc-sims', type=int, default=200, help='Ordo simulations for --auto-recalc')
    ap.add_argument('--recalc-cpus', type=int, default=1, help='Ordo CPUs for --auto-recalc')
    ap.add_argument('--recalc-interval', type=int, default=900, help='Min seconds between periodic auto-recalcs')
    args = ap.parse_args()

    if not args.token:
        sys.exit('Error: provide --token or set CSRL_WORKER_TOKEN')

    CSRLWorker(args).run_forever(once=args.once)


if __name__ == '__main__':
    main()
