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
import hashlib
import json
import os
import platform
import re
import shlex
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
if SCRIPT_DIR not in sys.path:
    sys.path.insert(0, SCRIPT_DIR)

import recalc  # noqa: E402

TAG_RE = re.compile(r'^\[(\w+)\s+"(.*)"\]\s*$')
BENCH_NPS_RE = re.compile(r'Nodes/second\s*:\s*(\d+)', re.IGNORECASE)
VALID_RESULTS = {'1-0', '0-1', '1/2-1/2'}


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

    tmp_path = dest_path + '.part'
    print(f'[cache] Downloading {url}')
    with requests.get(url, stream=True, timeout=timeout) as resp:
        resp.raise_for_status()
        with open(tmp_path, 'wb') as fh:
            for chunk in resp.iter_content(chunk_size=65536):
                if chunk:
                    fh.write(chunk)

    if expected_sha256:
        actual = sha256_file(tmp_path)
        if actual.lower() != expected_sha256.lower():
            os.remove(tmp_path)
            raise RuntimeError(f'SHA-256 mismatch for {url}: expected {expected_sha256}, got {actual}')

    os.replace(tmp_path, dest_path)
    return dest_path


def ensure_executable(path):
    if platform.system() != 'Windows' and os.path.isfile(path):
        st = os.stat(path)
        os.chmod(path, st.st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)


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
        self.cutechess = args.cutechess
        self.fastshatranj = args.fastshatranj or ''
        self.rating_list_filter = args.list_slug or ''
        self.max_pairs = args.max_pairs
        self.poll_interval = max(5, int(args.poll_interval))
        self.cache_dir = os.path.abspath(args.cache_dir)
        self.pgn_dir = os.path.abspath(args.pgn_dir)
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

    def register(self):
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

        # 2) Download artifact from server manifest
        artifact = eng_info.get('artifact') or {}
        url = artifact.get('url')
        if not url:
            raise RuntimeError(
                f'Engine "{name}" ({slug}) has no artifact URL for {self.platform} and no --local-engines override'
            )

        eng_dir = os.path.join(self.cache_dir, 'engines', slug)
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
        for fspec in eng_info.get('files') or []:
            furl = fspec.get('url')
            if not furl:
                continue
            target_name = fspec.get('name') or os.path.basename(furl.split('?')[0])
            download_file(furl, os.path.join(eng_dir, target_name), expected_sha256=fspec.get('sha256', ''))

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

                proc = subprocess.run(cmd)
                if proc.returncode != 0:
                    raise RuntimeError(f'Match runner exited with code {proc.returncode}')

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
    ap.add_argument('--cutechess', default='cutechess-cli', help='Path to cutechess-cli (used when --fastshatranj is not set)')
    ap.add_argument('--fastshatranj', default='', help='Path to fastshatranj binary (supports both UCI & XBoard Shatranj)')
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
