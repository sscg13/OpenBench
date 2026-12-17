from django.db.models import Q
from django.http import Http404, HttpResponse
from django.shortcuts import get_object_or_404, render

from .models import (
    Engine,
    EngineFamily,
    Game,
    HeadToHead,
    Matchup,
    RatingEntry,
    RatingList,
    WorkBatch,
    Worker,
)


def _resolve_rating_list(slug=None):
    all_lists = list(RatingList.objects.all())
    if slug:
        for rl in all_lists:
            if rl.slug == slug:
                return rl, all_lists
        raise Http404('Rating list not found')
    for rl in all_lists:
        if rl.is_default:
            return rl, all_lists
    return (all_lists[0] if all_lists else None), all_lists


def ratings_view(request, slug=None):
    rlist, all_lists = _resolve_rating_list(slug)
    view_mode = request.GET.get('view', 'main')
    show_full = view_mode == 'full'

    entries = []
    total_games = 0
    if rlist is not None:
        all_entries = list(
            RatingEntry.objects.filter(rating_list=rlist)
            .select_related('engine', 'engine__family')
            .order_by('rank')
        )
        total_games = Game.objects.filter(rating_list=rlist).count()
        if not total_games and all_entries:
            total_games = sum(e.played for e in all_entries) // 2

        if show_full:
            entries = all_entries
        else:
            seen_families = set()
            for e in all_entries:
                fam_id = e.engine.family_id
                if fam_id is None or fam_id not in seen_families:
                    entries.append(e)
                    if fam_id is not None:
                        seen_families.add(fam_id)

    active_matchups_count = Matchup.objects.filter(
        status__in=[Matchup.STATUS_QUEUED, Matchup.STATUS_RUNNING]
    ).count()

    return render(request, 'csrl/ratings.html', {
        'rlist': rlist,
        'all_lists': all_lists,
        'entries': entries,
        'show_full': show_full,
        'total_games': total_games,
        'active_matchups_count': active_matchups_count,
        'nav_active': 'ratings',
    })


def engine_view(request, slug, engine_slug):
    rlist, all_lists = _resolve_rating_list(slug)
    engine = get_object_or_404(Engine.objects.select_related('family'), slug=engine_slug)
    entry = RatingEntry.objects.filter(rating_list=rlist, engine=engine).first()
    opponents = list(
        HeadToHead.objects.filter(rating_list=rlist, engine=engine)
        .select_related('opponent')
        .order_by('-diff', 'opponent__name')
    )
    recent_games = list(
        Game.objects.filter(rating_list=rlist)
        .filter(Q(white=engine) | Q(black=engine))
        .select_related('white', 'black')
        .order_by('-played_at', '-id')[:25]
    )

    return render(request, 'csrl/engine.html', {
        'rlist': rlist,
        'all_lists': all_lists,
        'engine': engine,
        'entry': entry,
        'opponents': opponents,
        'recent_games': recent_games,
        'nav_active': 'ratings',
    })


def family_view(request, slug, family_slug):
    rlist, all_lists = _resolve_rating_list(slug)
    family = get_object_or_404(EngineFamily, slug=family_slug)
    entries = list(
        RatingEntry.objects.filter(rating_list=rlist, engine__family=family)
        .select_related('engine')
        .order_by('rank')
    )
    return render(request, 'csrl/family.html', {
        'rlist': rlist,
        'all_lists': all_lists,
        'family': family,
        'entries': entries,
        'nav_active': 'ratings',
    })


def queue_view(request):
    _, all_lists = _resolve_rating_list(None)
    active_matchups = list(
        Matchup.objects.filter(status__in=[Matchup.STATUS_RUNNING, Matchup.STATUS_QUEUED, Matchup.STATUS_PAUSED])
        .select_related('rating_list', 'engine_a', 'engine_b')
        .order_by('-priority', 'created_at', 'id')
    )
    recent_finished = list(
        Matchup.objects.filter(status=Matchup.STATUS_FINISHED)
        .select_related('rating_list', 'engine_a', 'engine_b')
        .order_by('-updated_at', '-id')[:25]
    )
    workers = list(Worker.objects.all().order_by('-last_seen', 'name'))
    active_batches = list(
        WorkBatch.objects.filter(status=WorkBatch.STATUS_LEASED)
        .select_related('matchup', 'matchup__engine_a', 'matchup__engine_b', 'worker')
        .order_by('expires_at')[:30]
    )

    return render(request, 'csrl/queue.html', {
        'all_lists': all_lists,
        'active_matchups': active_matchups,
        'recent_finished': recent_finished,
        'workers': workers,
        'active_batches': active_batches,
        'nav_active': 'queue',
    })


def game_pgn_download(request, game_id):
    game = get_object_or_404(Game.objects.select_related('white', 'black'), id=game_id)
    pgn = game.get_pgn()
    if not pgn:
        raise Http404('Full PGN is not stored for this game')
    resp = HttpResponse(pgn, content_type='application/x-chess-pgn; charset=utf-8')
    resp['Content-Disposition'] = f'attachment; filename="csrl_game_{game.id}.pgn"'
    return resp
