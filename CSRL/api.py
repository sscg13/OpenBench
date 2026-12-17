"""JSON API endpoints for CSRL distributed workers and offloaded Ordo publishing."""

import datetime
import hmac
import json
import re

from django.conf import settings
from django.db import transaction
from django.http import JsonResponse
from django.shortcuts import get_object_or_404
from django.utils import timezone
from django.views.decorators.csrf import csrf_exempt
from django.views.decorators.http import require_GET, require_POST

from .models import Engine, Game, Matchup, RatingList, WorkBatch, Worker
from .ordo import apply_ordo_payload, serialize_rating_list_json

PGN_COMMENT_RE = re.compile(r'\{[^}]*\}')
RESULT_TO_CODE = {
    Game.RESULT_WHITE: 1,
    Game.RESULT_DRAW: 0,
    Game.RESULT_BLACK: -1,
}


def _check_worker_auth(request):
    """Require CSRL_WORKER_TOKEN (Bearer or X-CSRL-Token) or staff Django session."""
    if getattr(request, 'user', None) and request.user.is_authenticated and request.user.is_staff:
        return None

    expected = getattr(settings, 'CSRL_WORKER_TOKEN', '') or ''
    if not expected:
        return JsonResponse({'error': 'CSRL_WORKER_TOKEN is not configured on the server'}, status=503)

    provided = ''
    auth_header = request.META.get('HTTP_AUTHORIZATION', '')
    if auth_header.startswith('Bearer '):
        provided = auth_header[7:].strip()
    elif request.META.get('HTTP_X_CSRL_TOKEN'):
        provided = request.META['HTTP_X_CSRL_TOKEN'].strip()

    if not provided or not hmac.compare_digest(provided, expected):
        return JsonResponse({'error': 'Unauthorized'}, status=401)
    return None


def _parse_json_body(request):
    try:
        if not request.body:
            return {}
        return json.loads(request.body.decode('utf-8'))
    except (ValueError, UnicodeDecodeError):
        return None


def _scale_time_control(tc_str, scale):
    """Scale a cutechess TC string (e.g. '60+1' or '40/60+1') by hardware clock factor."""
    if not scale or abs(scale - 1.0) < 1e-4:
        return tc_str

    def scale_part(val):
        num = float(val) * scale
        return f'{num:.3f}'.rstrip('0').rstrip('.')

    moves_prefix = ''
    rest = tc_str.strip()
    if '/' in rest:
        moves_prefix, rest = rest.split('/', 1)
        moves_prefix += '/'
    if '+' in rest:
        base, inc = rest.split('+', 1)
        return f'{moves_prefix}{scale_part(base)}+{scale_part(inc)}'
    return f'{moves_prefix}{scale_part(rest)}'


def _engine_manifest(engine, platform_name):
    artifacts = engine.artifacts or {}
    platform_key = platform_name.lower()
    artifact = artifacts.get(platform_key) or artifacts.get('any') or {}
    return {
        'id': engine.id,
        'name': engine.name,
        'slug': engine.slug,
        'protocol': engine.protocol,
        'options': engine.options or {},
        'extra_args': engine.extra_args or '',
        'artifact': artifact,
        'files': artifacts.get('files') or [],
    }


def _compact_pgn(pgn_text):
    if not pgn_text:
        return ''
    cleaned = PGN_COMMENT_RE.sub('', pgn_text)
    cleaned = re.sub(r'[ \t]{2,}', ' ', cleaned)
    return cleaned.strip()


def _upsert_worker(data):
    name = (data.get('worker_name') or data.get('name') or '').strip()
    if not name:
        return None
    fields = {
        'platform': (data.get('platform') or 'linux').strip().lower(),
        'concurrency': max(1, int(data.get('concurrency') or 1)),
        'last_seen': timezone.now(),
    }
    if 'arch' in data and data.get('arch') is not None:
        fields['arch'] = str(data['arch']).strip()
    if data.get('runner'):
        fields['runner'] = str(data['runner']).strip().lower()
    if data.get('bench_nps') is not None:
        fields['bench_nps'] = max(0, int(data['bench_nps']))
    if 'status_note' in data:
        fields['status_note'] = str(data.get('status_note') or '')[:256]

    create_defaults = {'arch': '', 'runner': 'cutechess', **fields}
    worker, created = Worker.objects.get_or_create(name=name, defaults=create_defaults)
    if not created:
        for k, v in fields.items():
            setattr(worker, k, v)
        worker.save(update_fields=list(fields.keys()))
    return worker


@csrf_exempt
@require_POST
def worker_register(request):
    err = _check_worker_auth(request)
    if err:
        return err
    data = _parse_json_body(request)
    if data is None:
        return JsonResponse({'error': 'Invalid JSON body'}, status=400)

    worker = _upsert_worker(data)
    if worker is None:
        return JsonResponse({'error': 'Missing worker_name'}, status=400)

    return JsonResponse({
        'ok': True,
        'worker_id': worker.id,
        'worker_name': worker.name,
        'server_time': timezone.now().isoformat(),
    })


@csrf_exempt
@require_POST
def work_claim(request):
    err = _check_worker_auth(request)
    if err:
        return err
    data = _parse_json_body(request)
    if data is None:
        return JsonResponse({'error': 'Invalid JSON body'}, status=400)

    worker_name = (data.get('worker_name') or data.get('name') or '').strip()
    if not worker_name:
        return JsonResponse({'error': 'Missing worker_name'}, status=400)

    platform_name = (data.get('platform') or 'linux').strip().lower()
    supported_protocols = [
        p.lower() for p in (data.get('protocols') or ['uci', 'xboard'])
    ]
    rating_list_slug = (data.get('rating_list') or '').strip()
    max_pairs = data.get('max_pairs')
    max_pairs = max(1, int(max_pairs)) if max_pairs else None
    lease_minutes = getattr(settings, 'CSRL_BATCH_LEASE_MINUTES', 45)
    now = timezone.now()
    expires_at = now + datetime.timedelta(minutes=lease_minutes)

    with transaction.atomic(using='csrl'):
        worker = _upsert_worker(data)

        # Expire stale leases across active matchups
        WorkBatch.objects.filter(
            status=WorkBatch.STATUS_LEASED,
            expires_at__lte=now,
        ).update(status=WorkBatch.STATUS_EXPIRED)

        matchups = (
            Matchup.objects.filter(status__in=[Matchup.STATUS_QUEUED, Matchup.STATUS_RUNNING])
            .select_related('rating_list', 'engine_a', 'engine_b')
            .order_by('-priority', 'created_at', 'id')
        )
        if rating_list_slug:
            matchups = matchups.filter(rating_list__slug=rating_list_slug)

        chosen_batch = None
        chosen_matchup = None

        for matchup in matchups:
            eng_a, eng_b = matchup.engine_a, matchup.engine_b
            if not (eng_a.supports_platform(platform_name) and eng_b.supports_platform(platform_name)):
                continue
            if eng_a.protocol.lower() not in supported_protocols or eng_b.protocol.lower() not in supported_protocols:
                continue

            # 1) Reclaim an expired batch if available
            expired = (
                WorkBatch.objects.filter(matchup=matchup, status=WorkBatch.STATUS_EXPIRED)
                .order_by('start_pair_idx', 'id')
                .first()
            )
            if expired is not None:
                expired.status = WorkBatch.STATUS_LEASED
                expired.worker = worker
                expired.leased_at = now
                expired.expires_at = expires_at
                expired.save(update_fields=['status', 'worker', 'leased_at', 'expires_at'])
                if matchup.status != Matchup.STATUS_RUNNING:
                    matchup.status = Matchup.STATUS_RUNNING
                    matchup.save(update_fields=['status', 'updated_at'])
                chosen_batch = expired
                chosen_matchup = matchup
                break

            # 2) Otherwise allocate fresh opening pairs
            remaining = matchup.target_pairs - matchup.next_pair_idx
            if remaining <= 0:
                # Check if everything is actually finished
                has_open = WorkBatch.objects.filter(
                    matchup=matchup,
                    status__in=[WorkBatch.STATUS_LEASED, WorkBatch.STATUS_EXPIRED],
                ).exists()
                if not has_open:
                    matchup.status = Matchup.STATUS_FINISHED
                    matchup.save(update_fields=['status', 'updated_at'])
                continue

            batch_size = matchup.effective_batch_pairs
            if max_pairs is not None:
                batch_size = min(batch_size, max_pairs)
            pair_count = min(remaining, batch_size)

            start_idx = matchup.next_pair_idx
            matchup.next_pair_idx += pair_count
            matchup.status = Matchup.STATUS_RUNNING
            matchup.save(update_fields=['next_pair_idx', 'status', 'updated_at'])

            chosen_batch = WorkBatch.objects.create(
                matchup=matchup,
                worker=worker,
                start_pair_idx=start_idx,
                pair_count=pair_count,
                status=WorkBatch.STATUS_LEASED,
                leased_at=now,
                expires_at=expires_at,
            )
            chosen_matchup = matchup
            break

    if chosen_batch is None:
        return JsonResponse({'work': None})

    rlist = chosen_matchup.rating_list
    clock_scale = 1.0
    if rlist.reference_nps > 0 and worker.bench_nps > 0:
        clock_scale = rlist.reference_nps / float(worker.bench_nps)

    return JsonResponse({
        'work': {
            'batch_id': chosen_batch.id,
            'matchup_id': chosen_matchup.id,
            'start_pair_idx': chosen_batch.start_pair_idx,
            'pair_count': chosen_batch.pair_count,
            'book_offset': chosen_matchup.book_offset,
            'expires_at': chosen_batch.expires_at.isoformat(),
            'rating_list': {
                'id': rlist.id,
                'slug': rlist.slug,
                'name': rlist.name,
                'time_control': rlist.time_control,
                'scaled_time_control': _scale_time_control(rlist.time_control, clock_scale),
                'clock_scale': round(clock_scale, 4),
                'hash_mb': rlist.hash_mb,
                'threads': rlist.threads,
                'book_name': rlist.book_name,
                'book_url': rlist.book_url,
                'book_sha256': rlist.book_sha256,
                'adjudication': rlist.adjudication or {},
                'reference_nps': rlist.reference_nps,
            },
            'engine_a': _engine_manifest(chosen_matchup.engine_a, platform_name),
            'engine_b': _engine_manifest(chosen_matchup.engine_b, platform_name),
        }
    })


@csrf_exempt
@require_POST
def work_heartbeat(request):
    err = _check_worker_auth(request)
    if err:
        return err
    data = _parse_json_body(request)
    if data is None:
        return JsonResponse({'error': 'Invalid JSON body'}, status=400)

    batch_id = data.get('batch_id')
    lease_minutes = getattr(settings, 'CSRL_BATCH_LEASE_MINUTES', 45)
    now = timezone.now()

    with transaction.atomic(using='csrl'):
        worker = _upsert_worker(data)
        if batch_id:
            updated = WorkBatch.objects.filter(
                id=batch_id,
                status=WorkBatch.STATUS_LEASED,
            ).update(expires_at=now + datetime.timedelta(minutes=lease_minutes))
            if not updated:
                return JsonResponse({'ok': False, 'error': 'Batch is no longer leased'}, status=409)

    return JsonResponse({
        'ok': True,
        'worker_name': worker.name if worker else None,
        'expires_at': (now + datetime.timedelta(minutes=lease_minutes)).isoformat(),
    })


@csrf_exempt
@require_POST
def work_submit(request):
    err = _check_worker_auth(request)
    if err:
        return err
    data = _parse_json_body(request)
    if data is None:
        return JsonResponse({'error': 'Invalid JSON body'}, status=400)

    batch_id = data.get('batch_id')
    games_payload = data.get('games')
    if not batch_id or not isinstance(games_payload, list):
        return JsonResponse({'error': 'batch_id and games list are required'}, status=400)

    store_pgn_mode = (getattr(settings, 'CSRL_STORE_PGN', 'none') or 'none').lower()
    valid_results = {Game.RESULT_WHITE, Game.RESULT_BLACK, Game.RESULT_DRAW}
    now = timezone.now()

    with transaction.atomic(using='csrl'):
        batch = (
            WorkBatch.objects.select_related('matchup', 'matchup__rating_list')
            .filter(id=batch_id)
            .first()
        )
        if batch is None:
            return JsonResponse({'error': 'Batch not found'}, status=404)
        if batch.status == WorkBatch.STATUS_DONE:
            return JsonResponse({'ok': True, 'duplicate': True, 'games_saved': 0})

        matchup = batch.matchup
        rlist = matchup.rating_list
        allowed_engine_ids = {matchup.engine_a_id, matchup.engine_b_id}
        worker = _upsert_worker(data)
        worker_name = worker.name if worker else (data.get('worker_name') or '')

        # Clear any partial games from an earlier aborted attempt on this exact batch
        Game.objects.filter(batch=batch).delete()

        game_objs = []
        wins_a = 0
        wins_b = 0
        draws = 0

        for idx, g in enumerate(games_payload):
            try:
                white_id = int(g['white_id'])
                black_id = int(g['black_id'])
                result = str(g['result']).strip()
            except (KeyError, TypeError, ValueError):
                return JsonResponse({'error': f'Malformed game entry at index {idx}'}, status=400)

            if white_id not in allowed_engine_ids or black_id not in allowed_engine_ids or white_id == black_id:
                return JsonResponse({'error': f'Invalid engine IDs at game index {idx}'}, status=400)
            if result not in valid_results:
                return JsonResponse({'error': f'Invalid result {result!r} at game index {idx}'}, status=400)

            if result == Game.RESULT_DRAW:
                draws += 1
            elif (result == Game.RESULT_WHITE and white_id == matchup.engine_a_id) or (
                result == Game.RESULT_BLACK and black_id == matchup.engine_a_id
            ):
                wins_a += 1
            else:
                wins_b += 1

            obj = Game(
                rating_list=rlist,
                matchup=matchup,
                batch=batch,
                pair_idx=g.get('pair_idx'),
                game_in_pair=int(g.get('game_in_pair') or 0),
                white_id=white_id,
                black_id=black_id,
                result=result,
                termination=str(g.get('termination') or '')[:32],
                ply_count=int(g['ply_count']) if g.get('ply_count') is not None else None,
                worker_name=worker_name[:128],
                played_at=now,
            )
            pgn_text = g.get('pgn') or ''
            if store_pgn_mode == 'full' and pgn_text:
                obj.set_pgn(pgn_text)
            elif store_pgn_mode == 'compact' and pgn_text:
                obj.set_pgn(_compact_pgn(pgn_text))
            game_objs.append(obj)

        Game.objects.bulk_create(game_objs)

        batch.status = WorkBatch.STATUS_DONE
        batch.completed_at = now
        if worker is not None:
            batch.worker = worker
        batch.save(update_fields=['status', 'completed_at', 'worker'])

        matchup.wins_a += wins_a
        matchup.draws += draws
        matchup.wins_b += wins_b
        matchup.completed_pairs += batch.pair_count

        has_open = WorkBatch.objects.filter(
            matchup=matchup,
            status__in=[WorkBatch.STATUS_LEASED, WorkBatch.STATUS_EXPIRED],
        ).exists()
        if matchup.next_pair_idx >= matchup.target_pairs and not has_open:
            matchup.status = Matchup.STATUS_FINISHED
        matchup.save(update_fields=['wins_a', 'draws', 'wins_b', 'completed_pairs', 'status', 'updated_at'])

        rlist.needs_recalc = True
        rlist.save(update_fields=['needs_recalc'])

        if worker is not None:
            worker.games_completed += len(game_objs)
            worker.last_seen = now
            worker.save(update_fields=['games_completed', 'last_seen'])

    return JsonResponse({
        'ok': True,
        'games_saved': len(game_objs),
        'matchup_status': matchup.status,
        'matchup_completed_pairs': matchup.completed_pairs,
        'matchup_target_pairs': matchup.target_pairs,
    })


@require_GET
def ratings_export(request, slug):
    """Compact game-results export for offloaded Ordo calculation on a worker PC."""
    err = _check_worker_auth(request)
    if err:
        return err
    rlist = get_object_or_404(RatingList, slug=slug)

    games_qs = Game.objects.filter(rating_list=rlist).values_list('white_id', 'black_id', 'result')
    used_engine_ids = set()
    compact_games = []
    for white_id, black_id, result in games_qs.iterator(chunk_size=5000):
        used_engine_ids.add(white_id)
        used_engine_ids.add(black_id)
        compact_games.append([white_id, black_id, RESULT_TO_CODE.get(result, 0)])

    engines_map = {
        str(eid): name
        for eid, name in Engine.objects.filter(id__in=used_engine_ids).values_list('id', 'name')
    }

    return JsonResponse({
        'rating_list': {
            'id': rlist.id,
            'slug': rlist.slug,
            'name': rlist.name,
            'anchor_engine': rlist.anchor_engine.name if rlist.anchor_engine_id else None,
            'anchor_elo': rlist.anchor_elo,
            'needs_recalc': rlist.needs_recalc,
            'last_recalc_at': rlist.last_recalc_at.isoformat() if rlist.last_recalc_at else None,
        },
        'engines': engines_map,
        'games': compact_games,
    })


@csrf_exempt
@require_POST
def ratings_publish(request, slug):
    """Publish Ordo ratings computed locally on a worker PC."""
    err = _check_worker_auth(request)
    if err:
        return err
    data = _parse_json_body(request)
    if data is None or 'engines' not in data:
        return JsonResponse({'error': 'Expected JSON payload with engines list'}, status=400)

    rlist = get_object_or_404(RatingList, slug=slug)
    entries_count, h2h_count = apply_ordo_payload(rlist, data)
    return JsonResponse({
        'ok': True,
        'rating_list': rlist.slug,
        'entries_updated': entries_count,
        'h2h_updated': h2h_count,
    })


@require_GET
def ratings_data_json(request, slug=None):
    """Public JSON endpoint matching the original CSRL data.json format."""
    if slug:
        rlist = get_object_or_404(RatingList, slug=slug)
    else:
        rlist = RatingList.objects.filter(is_default=True).first() or RatingList.objects.first()
        if rlist is None:
            return JsonResponse({'white_advantage': None, 'draw_rate': None, 'engines': []})
    return JsonResponse(serialize_rating_list_json(rlist))
