"""Ordo PGN generation, output parsing, and DB publication for CSRL."""

import math
import os
import re
import subprocess
import tempfile

from django.db import transaction
from django.utils import timezone

from .models import Engine, Game, HeadToHead, RatingEntry, RatingList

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


def parse_ratings_text(text):
    engines = []
    white_adv = None
    draw_rate = None
    for line in text.splitlines():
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
    return engines, white_adv, draw_rate


def parse_matchup_text(text):
    opponents_by_rank = {}
    header_records = {}
    current = None
    for line in text.splitlines():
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
    return opponents_by_rank, header_records


def build_ordo_payload(ratings_text, matchup_text):
    engines, white_adv, draw_rate = parse_ratings_text(ratings_text)
    opponents_by_rank, header_records = parse_matchup_text(matchup_text)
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


def write_minimal_pgn(games_iter, pgn_path):
    """Write minimal Ordo-compatible PGN (header + result only) for speed & tiny size."""
    count = 0
    with open(pgn_path, 'w', encoding='utf-8') as fh:
        for white_name, black_name, result in games_iter:
            w = white_name.replace('"', "'")
            b = black_name.replace('"', "'")
            fh.write(f'[White "{w}"]\n[Black "{b}"]\n[Result "{result}"]\n\n{result}\n\n')
            count += 1
    return count


def run_ordo_binary(games_iter, ordo_bin='ordo', anchor_name=None, anchor_elo=2000.0, sims=100, cpus=1):
    with tempfile.TemporaryDirectory(prefix='csrl_ordo_') as tmp:
        pgn_path = os.path.join(tmp, 'games.pgn')
        ratings_path = os.path.join(tmp, 'ratings.txt')
        matchup_path = os.path.join(tmp, 'matchup.txt')

        count = write_minimal_pgn(games_iter, pgn_path)
        if count == 0:
            return {'white_advantage': None, 'draw_rate': None, 'engines': []}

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
        if anchor_name:
            cmd.extend(['-A', anchor_name, '-a', str(anchor_elo)])
        else:
            cmd.extend(['-a', str(anchor_elo)])

        proc = subprocess.run(cmd, capture_output=True, text=True)
        if proc.returncode != 0:
            raise RuntimeError(f'Ordo exited with code {proc.returncode}: {proc.stderr or proc.stdout}')

        with open(ratings_path, encoding='utf-8', errors='replace') as fh:
            ratings_text = fh.read()
        with open(matchup_path, encoding='utf-8', errors='replace') as fh:
            matchup_text = fh.read()

        return build_ordo_payload(ratings_text, matchup_text)


def apply_ordo_payload(rating_list, payload, create_missing_engines=False):
    """Persist an Ordo payload atomically into RatingEntry and HeadToHead tables."""
    engines_data = payload.get('engines') or []
    white_adv = payload.get('white_advantage')
    draw_rate = payload.get('draw_rate')

    with transaction.atomic(using='csrl'):
        existing = {e.name: e for e in Engine.objects.all()}

        def resolve_engine(name):
            eng = existing.get(name)
            if eng is None and create_missing_engines:
                eng = Engine.objects.create(name=name)
                existing[name] = eng
            return eng

        RatingEntry.objects.filter(rating_list=rating_list).delete()
        HeadToHead.objects.filter(rating_list=rating_list).delete()

        entry_objs = []
        h2h_objs = []

        for idx, item in enumerate(engines_data, start=1):
            eng = resolve_engine(item['name'])
            if eng is None:
                continue
            rec = item.get('record') or {}
            entry_objs.append(RatingEntry(
                rating_list=rating_list,
                engine=eng,
                rank=int(item.get('rank') or idx),
                rating=float(item['rating']),
                error=None if item.get('error') is None else float(item['error']),
                points=float(item.get('points', 0.0)),
                played=int(item.get('played', 0)),
                pct=float(item.get('pct', 0.0)),
                wins=int(rec.get('wins', 0)),
                draws=int(rec.get('draws', 0)),
                losses=int(rec.get('losses', 0)),
            ))

            for opp_item in item.get('opponents') or []:
                opp = resolve_engine(opp_item['name'])
                if opp is None:
                    continue
                h2h_objs.append(HeadToHead(
                    rating_list=rating_list,
                    engine=eng,
                    opponent=opp,
                    games=int(opp_item.get('games', 0)),
                    wins=int(opp_item.get('wins', 0)),
                    draws=int(opp_item.get('draws', 0)),
                    losses=int(opp_item.get('losses', 0)),
                    pct=float(opp_item.get('pct', 0.0)),
                    diff=_finite_float(opp_item.get('diff'), 0.0),
                    sd=_finite_float(opp_item.get('sd'), 0.0),
                    cfs=_finite_float(opp_item.get('cfs'), 50.0),
                ))

        RatingEntry.objects.bulk_create(entry_objs)
        HeadToHead.objects.bulk_create(h2h_objs)

        rating_list.white_advantage = white_adv['value'] if white_adv else None
        rating_list.white_advantage_error = white_adv['error'] if white_adv else None
        rating_list.draw_rate = draw_rate['value'] if draw_rate else None
        rating_list.draw_rate_error = draw_rate['error'] if draw_rate else None
        rating_list.needs_recalc = False
        rating_list.last_recalc_at = timezone.now()
        rating_list.save(update_fields=[
            'white_advantage', 'white_advantage_error',
            'draw_rate', 'draw_rate_error',
            'needs_recalc', 'last_recalc_at',
        ])

    return len(entry_objs), len(h2h_objs)


def recalculate_rating_list(rating_list, ordo_bin='ordo', sims=100, cpus=1):
    games = (
        Game.objects.filter(rating_list=rating_list)
        .select_related('white', 'black')
        .values_list('white__name', 'black__name', 'result')
    )
    anchor_name = rating_list.anchor_engine.name if rating_list.anchor_engine_id else None
    payload = run_ordo_binary(
        games.iterator(chunk_size=2000),
        ordo_bin=ordo_bin,
        anchor_name=anchor_name,
        anchor_elo=rating_list.anchor_elo,
        sims=sims,
        cpus=cpus,
    )
    return apply_ordo_payload(rating_list, payload)


def serialize_rating_list_json(rating_list):
    """Export rating list in the same JSON schema used by the original static CSRL site."""
    entries = list(
        RatingEntry.objects.filter(rating_list=rating_list)
        .select_related('engine', 'engine__family')
        .order_by('rank')
    )
    h2h_map = {}
    for row in (
        HeadToHead.objects.filter(rating_list=rating_list)
        .select_related('opponent')
        .order_by('-diff', 'opponent__name')
    ):
        h2h_map.setdefault(row.engine_id, []).append({
            'name': row.opponent.name,
            'slug': row.opponent.slug,
            'games': row.games,
            'wins': row.wins,
            'draws': row.draws,
            'losses': row.losses,
            'pct': row.pct,
            'diff': row.diff,
            'sd': row.sd,
            'cfs': row.cfs,
        })

    white_adv = None
    if rating_list.white_advantage is not None:
        white_adv = {
            'value': rating_list.white_advantage,
            'error': rating_list.white_advantage_error or 0.0,
        }
    draw_rate = None
    if rating_list.draw_rate is not None:
        draw_rate = {
            'value': rating_list.draw_rate,
            'error': rating_list.draw_rate_error or 0.0,
        }

    engines_out = []
    for e in entries:
        engines_out.append({
            'rank': e.rank,
            'name': e.engine.name,
            'slug': e.engine.slug,
            'family': e.engine.family.name if e.engine.family else None,
            'tags': list(e.engine.tags or []),
            'rating': e.rating,
            'error': e.error,
            'points': e.points,
            'played': e.played,
            'pct': e.pct,
            'record': {'wins': e.wins, 'draws': e.draws, 'losses': e.losses},
            'opponents': h2h_map.get(e.engine_id, []),
        })

    return {
        'rating_list': {
            'name': rating_list.name,
            'slug': rating_list.slug,
            'time_control': rating_list.time_control,
            'hash_mb': rating_list.hash_mb,
            'book_name': rating_list.book_name,
            'last_recalc_at': rating_list.last_recalc_at.isoformat() if rating_list.last_recalc_at else None,
        },
        'white_advantage': white_adv,
        'draw_rate': draw_rate,
        'engines': engines_out,
    }
