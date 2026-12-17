#!/usr/bin/env python3
"""
recalc.py - Offloaded Ordo rating recalculator for CSRL.

Pulls compact game results from PythonAnywhere, runs Ordo locally on your fast
machine (consuming zero PythonAnywhere CPU-seconds), and publishes the updated
ratings and head-to-head stats back to the server.

Usage:
    python CSRLWorker/recalc.py \
        --server https://yourname.pythonanywhere.com \
        --token  YOUR_CSRL_WORKER_TOKEN \
        --list   1m-1s \
        --ordo   ordo \
        --sims   200 \
        --cpus   4
"""

import argparse
import math
import os
import re
import subprocess
import sys
import tempfile

import requests

CODE_TO_RESULT = {
    1: '1-0',
    0: '1/2-1/2',
    -1: '0-1',
}

RATINGS_LINE = re.compile(
    r'^\s*\d+\s+(?P<name>.+?)\s*:\s*(?P<rating>\S+)\s+(?P<error>\S+)\s+'
    r'(?P<points>[\d.]+)\s+(?P<played>\d+)\s+(?P<pct>[\d.]+)\s*$'
)
WHITE_ADV = re.compile(r'White advantage\s*=\s*([+-]?[\d.]+)(?:\s*\+/-\s*([\d.]+))?')
DRAW_RATE = re.compile(r'Draw rate.*?=\s*([\d.]+)\s*%(?:\s*\+/-\s*([\d.]+))?')
HEADER_LINE = re.compile(
    r'^\s*(?P<rank>\d+)\)\s.*?:\s*(?P<played>\d+)\s*'
    r'\(\+(?P<wins>\d+),=(?P<draws>\d+),-(?P<losses>\d+)\),\s*(?P<pct>[\d.]+)\s*%'
)
VS_LINE = re.compile(
    r'^\s*(?P<name>.*\S)\s+:\s*(?P<games>\d+)\s*'
    r'\(\s*(?P<wins>\d+),\s*(?P<draws>\d+),\s*(?P<losses>\d+)\),\s*(?P<pct>[\d.]+)\s*:\s*'
    r'(?P<diff>[+-]?[\d.]+)'
    r'(?:,\s*(?P<sd>\S+),\s*(?P<cfs>\S+))?\s*$'
)


def _finite_float(value, default):
    if value is None:
        return default
    try:
        num = float(value)
    except ValueError:
        return default
    return num if math.isfinite(num) else default


def parse_ordo_outputs(ratings_text, matchup_text):
    engines = []
    white_adv = None
    draw_rate = None
    for line in ratings_text.splitlines():
        m = RATINGS_LINE.match(line)
        if m:
            err = m.group('error')
            engines.append({
                'rank': len(engines) + 1,
                'name': m.group('name').strip(),
                'rating': float(m.group('rating')),
                'error': None if err == '----' else float(err),
                'points': float(m.group('points')),
                'played': int(m.group('played')),
                'pct': float(m.group('pct')),
            })
            continue
        wa = WHITE_ADV.search(line)
        if wa:
            white_adv = {'value': float(wa.group(1)), 'error': float(wa.group(2) or 0.0)}
        dr = DRAW_RATE.search(line)
        if dr:
            draw_rate = {'value': float(dr.group(1)), 'error': float(dr.group(2) or 0.0)}

    opponents_by_rank = {}
    header_records = {}
    current = None
    for line in matchup_text.splitlines():
        h = HEADER_LINE.match(line)
        if h:
            current = int(h.group('rank'))
            opponents_by_rank[current] = []
            header_records[current] = {
                'wins': int(h.group('wins')),
                'draws': int(h.group('draws')),
                'losses': int(h.group('losses')),
            }
            continue
        stripped = line.strip()
        if current is None or stripped.startswith('vs.') or not stripped:
            continue
        v = VS_LINE.match(line)
        if v:
            opponents_by_rank[current].append({
                'name': v.group('name').strip(),
                'games': int(v.group('games')),
                'wins': int(v.group('wins')),
                'draws': int(v.group('draws')),
                'losses': int(v.group('losses')),
                'pct': float(v.group('pct')),
                'diff': float(v.group('diff')),
                'sd': _finite_float(v.group('sd'), 0.0),
                'cfs': _finite_float(v.group('cfs'), 50.0),
            })

    for eng in engines:
        opps = opponents_by_rank.get(eng['rank'], [])
        eng['opponents'] = opps
        if opps:
            eng['record'] = {
                'wins': sum(o['wins'] for o in opps),
                'draws': sum(o['draws'] for o in opps),
                'losses': sum(o['losses'] for o in opps),
            }
        else:
            eng['record'] = header_records.get(eng['rank'], {'wins': 0, 'draws': 0, 'losses': 0})

    return {
        'white_advantage': white_adv,
        'draw_rate': draw_rate,
        'engines': engines,
    }


def recalc_and_publish(server, token, list_slug, ordo_bin='ordo', sims=200, cpus=1, force=False, timeout=60):
    base = server.rstrip('/')
    headers = {'Authorization': f'Bearer {token}'}

    resp = requests.get(f'{base}/csrl/api/ratings/{list_slug}/export/', headers=headers, timeout=timeout)
    resp.raise_for_status()
    exported = resp.json()

    rl = exported['rating_list']
    if not force and not rl.get('needs_recalc'):
        print(f'[recalc] {list_slug}: up to date (skipping).')
        return False

    games = exported.get('games') or []
    engines_map = exported.get('engines') or {}
    if not games:
        print(f'[recalc] {list_slug}: no games yet.')
        return False

    print(f'[recalc] {list_slug}: running Ordo on {len(games)} games (sims={sims}, cpus={cpus})...')
    with tempfile.TemporaryDirectory(prefix='csrl_recalc_') as tmp:
        pgn_path = os.path.join(tmp, 'games.pgn')
        ratings_path = os.path.join(tmp, 'ratings.txt')
        matchup_path = os.path.join(tmp, 'matchup.txt')

        with open(pgn_path, 'w', encoding='utf-8') as fh:
            for w_id, b_id, code in games:
                w = engines_map[str(w_id)].replace('"', "'")
                b = engines_map[str(b_id)].replace('"', "'")
                res = CODE_TO_RESULT.get(code, '1/2-1/2')
                fh.write(f'[White "{w}"]\n[Black "{b}"]\n[Result "{res}"]\n\n{res}\n\n')

        cmd = [
            ordo_bin,
            '-p', pgn_path,
            '-o', ratings_path,
            '-j', matchup_path,
            '-W',
            '-D',
            '-n', str(max(1, int(cpus))),
        ]
        if sims and int(sims) > 0:
            cmd.extend(['-s', str(int(sims))])
        if rl.get('anchor_engine'):
            cmd.extend(['-A', rl['anchor_engine'], '-a', str(rl.get('anchor_elo', 2000.0))])
        else:
            cmd.extend(['-a', str(rl.get('anchor_elo', 2000.0))])

        proc = subprocess.run(cmd, capture_output=True, text=True)
        if proc.returncode != 0:
            raise RuntimeError(f'Ordo failed ({proc.returncode}): {proc.stderr or proc.stdout}')

        with open(ratings_path, encoding='utf-8', errors='replace') as fh:
            ratings_text = fh.read()
        with open(matchup_path, encoding='utf-8', errors='replace') as fh:
            matchup_text = fh.read()

    payload = parse_ordo_outputs(ratings_text, matchup_text)
    pub = requests.post(
        f'{base}/csrl/api/ratings/{list_slug}/publish/',
        headers=headers,
        json=payload,
        timeout=timeout,
    )
    pub.raise_for_status()
    result = pub.json()
    print(f'[recalc] Published {list_slug}: {result.get("entries_updated")} ratings, {result.get("h2h_updated")} H2H rows.')
    return True


def main():
    ap = argparse.ArgumentParser(description='Offloaded Ordo recalculation publisher for CSRL')
    ap.add_argument('--server', required=True, help='Base URL, e.g. https://user.pythonanywhere.com')
    ap.add_argument('--token', default=os.environ.get('CSRL_WORKER_TOKEN', ''), help='CSRL_WORKER_TOKEN')
    ap.add_argument('--list', dest='list_slug', required=True, help='RatingList slug (e.g. 1m-1s)')
    ap.add_argument('--ordo', default='ordo', help='Path to ordo binary')
    ap.add_argument('--sims', type=int, default=200, help='Ordo error-bar simulations (-s)')
    ap.add_argument('--cpus', type=int, default=1, help='Ordo threads (-n)')
    ap.add_argument('--force', action='store_true', help='Recalculate even if needs_recalc is False')
    args = ap.parse_args()

    if not args.token:
        sys.exit('Error: provide --token or set CSRL_WORKER_TOKEN')

    recalc_and_publish(
        server=args.server,
        token=args.token,
        list_slug=args.list_slug,
        ordo_bin=args.ordo,
        sims=args.sims,
        cpus=args.cpus,
        force=args.force,
    )


if __name__ == '__main__':
    main()
