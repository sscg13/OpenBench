import datetime
import json
import os
import tempfile

from django.core.management import call_command
from django.test import Client, TestCase, override_settings
from django.utils import timezone

from CSRL.models import (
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
from CSRL.ordo import build_ordo_payload

SAMPLE_RATINGS_TXT = """
   # PLAYER          :  RATING  ERROR  POINTS  PLAYED   (%)
   1 Prolix 1.0      :  2100.0   25.5    14.0      20    70
   2 Nebiyu 1.6      :  1950.0   ----     6.0      20    30

White advantage = +22.50 +/- 12.00
Draw rate (equal opponents) = 18.50 % +/- 4.20
"""

SAMPLE_MATCHUP_TXT = """
  1) Prolix 1.0      : 20 (+12,=4,-4), 70.0 %
     vs.                       : games (  +,  =,  -),   (%) :   Diff,    SD, CFS (%)
     Nebiyu 1.6                :    20 ( 12,  4,  4),  70.0 : +150.0,  25.5,  100.0

  2) Nebiyu 1.6      : 20 (+4,=4,-12), 30.0 %
     vs.                       : games (  +,  =,  -),   (%) :   Diff,    SD, CFS (%)
     Prolix 1.0                :    20 (  4,  4, 12),  30.0 : -150.0,  25.5,    0.0
"""


@override_settings(CSRL_WORKER_TOKEN='secret-test-token', CSRL_STORE_PGN='none')
class CSRLWorkflowTests(TestCase):
    databases = {'default', 'csrl'}

    def setUp(self):
        self.client = Client()
        self.auth = {'HTTP_AUTHORIZATION': 'Bearer secret-test-token'}

        self.fam_prolix = EngineFamily.objects.create(name='Prolix')
        self.fam_nebiyu = EngineFamily.objects.create(name='Nebiyu')

        self.eng_prolix = Engine.objects.create(
            family=self.fam_prolix,
            name='Prolix 1.0',
            protocol=Engine.PROTOCOL_UCI,
            options={'UCI_Variant': 'shatranj'},
            platforms=['windows', 'linux'],
        )
        self.eng_nebiyu = Engine.objects.create(
            family=self.fam_nebiyu,
            name='Nebiyu 1.6',
            protocol=Engine.PROTOCOL_XBOARD,
            platforms=['windows'],
        )
        self.rlist = RatingList.objects.create(
            name='CSRL 1m+1s',
            slug='1m-1s',
            time_control='60+1',
            hash_mb=128,
            anchor_engine=self.eng_nebiyu,
            anchor_elo=1950.0,
            reference_nps=1000000,
            default_batch_pairs=2,
            is_default=True,
        )
        self.matchup = Matchup.objects.create(
            rating_list=self.rlist,
            engine_a=self.eng_prolix,
            engine_b=self.eng_nebiyu,
            target_pairs=4,
            priority=10,
        )

    def _post_json(self, url, payload, headers=None):
        return self.client.post(
            url,
            data=json.dumps(payload),
            content_type='application/json',
            **(headers if headers is not None else self.auth),
        )

    def test_auth_required(self):
        resp = self._post_json('/csrl/api/worker/register/', {'worker_name': 'pc1'}, headers={})
        self.assertEqual(resp.status_code, 401)

        with override_settings(CSRL_WORKER_TOKEN=''):
            resp = self._post_json('/csrl/api/worker/register/', {'worker_name': 'pc1'})
            self.assertEqual(resp.status_code, 503)

    def test_platform_and_protocol_filtering_and_clock_scaling(self):
        # Linux worker cannot claim a matchup containing Windows-only Nebiyu
        resp = self._post_json('/csrl/api/work/claim/', {
            'worker_name': 'linux-box',
            'platform': 'linux',
            'protocols': ['uci', 'xboard'],
            'bench_nps': 500000,
        })
        self.assertEqual(resp.status_code, 200)
        self.assertIsNone(resp.json()['work'])

        # Windows worker with UCI-only runner (fastshatranj) also skips xboard matchup
        resp = self._post_json('/csrl/api/work/claim/', {
            'worker_name': 'win-uci-only',
            'platform': 'windows',
            'protocols': ['uci'],
            'bench_nps': 500000,
        })
        self.assertEqual(resp.status_code, 200)
        self.assertIsNone(resp.json()['work'])

        # Windows worker with cutechess (uci + xboard) claims 2 pairs with 2x scaled TC
        resp = self._post_json('/csrl/api/work/claim/', {
            'worker_name': 'win-box',
            'platform': 'windows',
            'protocols': ['uci', 'xboard'],
            'bench_nps': 500000,
        })
        self.assertEqual(resp.status_code, 200)
        work = resp.json()['work']
        self.assertIsNotNone(work)
        self.assertEqual(work['start_pair_idx'], 0)
        self.assertEqual(work['pair_count'], 2)
        self.assertEqual(work['rating_list']['clock_scale'], 2.0)
        self.assertEqual(work['rating_list']['scaled_time_control'], '120+2')

    def test_lease_expiry_reclaim_and_submit(self):
        # Claim batch #1 on worker A
        claim1 = self._post_json('/csrl/api/work/claim/', {
            'worker_name': 'win-a',
            'platform': 'windows',
            'protocols': ['uci', 'xboard'],
        }).json()['work']
        batch_id = claim1['batch_id']

        # Force lease expiry
        WorkBatch.objects.filter(id=batch_id).update(
            expires_at=timezone.now() - datetime.timedelta(minutes=5)
        )

        # Worker B reclaims the exact same opening slice (0..1)
        claim2 = self._post_json('/csrl/api/work/claim/', {
            'worker_name': 'win-b',
            'platform': 'windows',
            'protocols': ['uci', 'xboard'],
        }).json()['work']
        self.assertEqual(claim2['batch_id'], batch_id)
        self.assertEqual(claim2['start_pair_idx'], 0)

        # Heartbeat succeeds
        hb = self._post_json('/csrl/api/work/heartbeat/', {
            'worker_name': 'win-b',
            'batch_id': batch_id,
        })
        self.assertEqual(hb.status_code, 200)
        self.assertTrue(hb.json()['ok'])

        # Submit 4 games (2 pairs) with PGN text; CSRL_STORE_PGN='none' should leave pgn_gz NULL
        games_payload = [
            {
                'pair_idx': 0, 'game_in_pair': 0,
                'white_id': self.eng_prolix.id, 'black_id': self.eng_nebiyu.id,
                'result': '1-0', 'termination': 'mate', 'ply_count': 61,
                'pgn': '[White "Prolix 1.0"]\n[Black "Nebiyu 1.6"]\n[Result "1-0"]\n\n1. e3 {+0.20/12} 1-0',
            },
            {
                'pair_idx': 0, 'game_in_pair': 1,
                'white_id': self.eng_nebiyu.id, 'black_id': self.eng_prolix.id,
                'result': '1/2-1/2', 'termination': 'repetition', 'ply_count': 80,
                'pgn': '[White "Nebiyu 1.6"]\n[Black "Prolix 1.0"]\n[Result "1/2-1/2"]\n\n1. d3 1/2-1/2',
            },
            {
                'pair_idx': 1, 'game_in_pair': 0,
                'white_id': self.eng_prolix.id, 'black_id': self.eng_nebiyu.id,
                'result': '0-1', 'termination': 'bare_king', 'ply_count': 94,
            },
            {
                'pair_idx': 1, 'game_in_pair': 1,
                'white_id': self.eng_nebiyu.id, 'black_id': self.eng_prolix.id,
                'result': '0-1', 'termination': 'mate', 'ply_count': 72,
            },
        ]
        sub = self._post_json('/csrl/api/work/submit/', {
            'worker_name': 'win-b',
            'platform': 'windows',
            'batch_id': batch_id,
            'games': games_payload,
        })
        self.assertEqual(sub.status_code, 200)
        self.assertEqual(sub.json()['games_saved'], 4)
        self.assertEqual(Game.objects.count(), 4)
        self.assertTrue(all(g.pgn_gz is None for g in Game.objects.all()))

        self.matchup.refresh_from_db()
        self.assertEqual(self.matchup.wins_a, 2)
        self.assertEqual(self.matchup.draws, 1)
        self.assertEqual(self.matchup.wins_b, 1)
        self.assertEqual(self.matchup.completed_pairs, 2)

        # Duplicate submission is idempotent
        dup = self._post_json('/csrl/api/work/submit/', {
            'worker_name': 'win-b',
            'batch_id': batch_id,
            'games': games_payload,
        })
        self.assertEqual(dup.status_code, 200)
        self.assertTrue(dup.json().get('duplicate'))
        self.assertEqual(Game.objects.count(), 4)

    def test_compact_pgn_storage_and_prune(self):
        with override_settings(CSRL_STORE_PGN='compact'):
            work = self._post_json('/csrl/api/work/claim/', {
                'worker_name': 'win-c',
                'platform': 'windows',
                'protocols': ['uci', 'xboard'],
            }).json()['work']
            self._post_json('/csrl/api/work/submit/', {
                'worker_name': 'win-c',
                'batch_id': work['batch_id'],
                'games': [
                    {
                        'pair_idx': 0, 'game_in_pair': 0,
                        'white_id': self.eng_prolix.id, 'black_id': self.eng_nebiyu.id,
                        'result': '1-0',
                        'pgn': '[White "Prolix 1.0"]\n\n1. e3 {+0.50/15 1.2s} d6 {+0.10/14} 1-0',
                    },
                ],
            })
        g = Game.objects.first()
        self.assertIsNotNone(g.pgn_gz)
        self.assertNotIn('+0.50/15', g.get_pgn())

        # Download endpoint works while stored
        dl = self.client.get(f'/csrl/game/{g.id}/pgn/')
        self.assertEqual(dl.status_code, 200)

        # Prune clears pgn_gz while keeping the Game row
        call_command('csrl_prune_pgns', keep_latest=0)
        g.refresh_from_db()
        self.assertIsNone(g.pgn_gz)
        self.assertEqual(Game.objects.count(), 1)

    def test_export_publish_and_public_views(self):
        Game.objects.create(
            rating_list=self.rlist,
            white=self.eng_prolix,
            black=self.eng_nebiyu,
            result=Game.RESULT_WHITE,
        )
        self.rlist.needs_recalc = True
        self.rlist.save(update_fields=['needs_recalc'])

        # Export compact games for offloaded Ordo
        exp = self.client.get('/csrl/api/ratings/1m-1s/export/', **self.auth)
        self.assertEqual(exp.status_code, 200)
        exp_data = exp.json()
        self.assertTrue(exp_data['rating_list']['needs_recalc'])
        self.assertEqual(len(exp_data['games']), 1)
        self.assertEqual(exp_data['games'][0][2], 1)

        # Publish parsed Ordo output
        payload = build_ordo_payload(SAMPLE_RATINGS_TXT, SAMPLE_MATCHUP_TXT)
        pub = self._post_json('/csrl/api/ratings/1m-1s/publish/', payload)
        self.assertEqual(pub.status_code, 200)
        self.assertEqual(pub.json()['entries_updated'], 2)
        self.assertEqual(pub.json()['h2h_updated'], 2)

        self.rlist.refresh_from_db()
        self.assertFalse(self.rlist.needs_recalc)
        self.assertAlmostEqual(self.rlist.draw_rate, 18.5)
        self.assertAlmostEqual(self.rlist.white_advantage, 22.5)

        # Public pages and JSON endpoint all render cleanly
        for url in [
            '/csrl/',
            '/csrl/?view=full',
            '/csrl/list/1m-1s/',
            f'/csrl/list/1m-1s/engine/{self.eng_prolix.slug}/',
            f'/csrl/list/1m-1s/family/{self.fam_prolix.slug}/',
            '/csrl/queue/',
            '/csrl/api/ratings/data.json',
            '/csrl/api/ratings/1m-1s/data.json',
        ]:
            resp = self.client.get(url)
            self.assertEqual(resp.status_code, 200, f'Expected 200 for {url}')

    def test_import_data_json_and_pgn_commands(self):
        payload = build_ordo_payload(SAMPLE_RATINGS_TXT, SAMPLE_MATCHUP_TXT)
        with tempfile.TemporaryDirectory() as tmp:
            json_path = os.path.join(tmp, 'data.json')
            with open(json_path, 'w', encoding='utf-8') as fh:
                json.dump(payload, fh)
            call_command('csrl_import_data_json', json_path, list_slug='imported-list', list_name='Imported')
            self.assertEqual(RatingEntry.objects.filter(rating_list__slug='imported-list').count(), 2)
            self.assertEqual(HeadToHead.objects.filter(rating_list__slug='imported-list').count(), 2)

            pgn_path = os.path.join(tmp, 'hist.pgn')
            with open(pgn_path, 'w', encoding='utf-8') as fh:
                fh.write('[White "Prolix 1.0"]\n[Black "Nebiyu 1.6"]\n[Result "1-0"]\n\n1. e3 1-0\n\n')
            call_command('csrl_import_pgn', pgn_path, '--list', 'imported-list', '--store-pgn', 'none')
            self.assertEqual(Game.objects.filter(rating_list__slug='imported-list').count(), 1)

    def test_database_isolation(self):
        from django.db import connections
        default_tables = set(connections['default'].introspection.table_names())
        csrl_tables = set(connections['csrl'].introspection.table_names())
        self.assertFalse(any(t.startswith('CSRL_') for t in default_tables))
        self.assertTrue(any(t.startswith('CSRL_') for t in csrl_tables))
        self.assertFalse(any(t.startswith('OpenBench_') for t in csrl_tables))

    def test_bulk_matchup_skips_within_family(self):
        from django.contrib.auth import get_user_model
        User = get_user_model()
        staff = User.objects.create_superuser('csrladmin', 'admin@example.com', 'pw123456')
        self.client.force_login(staff)

        eng_prolix2 = Engine.objects.create(
            family=self.fam_prolix,
            name='Prolix 2.0',
            protocol=Engine.PROTOCOL_UCI,
        )
        eng_solo_a = Engine.objects.create(family=None, name='Solo A', protocol=Engine.PROTOCOL_UCI)
        eng_solo_b = Engine.objects.create(family=None, name='Solo B', protocol=Engine.PROTOCOL_UCI)

        Matchup.objects.all().delete()

        # Round-robin with skip_same_family=on skips (Prolix 1.0, Prolix 2.0), keeps None-family pairs
        rr_url = '/admin/CSRL/matchup/create-round-robin/'
        engines = [self.eng_prolix.pk, eng_prolix2.pk, eng_solo_a.pk, eng_solo_b.pk]
        resp = self.client.post(rr_url, {
            'rating_list': self.rlist.pk,
            'engines': engines,
            'target_pairs': 10,
            'priority': 0,
            'book_offset': 0,
            'skip_same_family': 'on',
        })
        self.assertEqual(resp.status_code, 302)
        pairs = {(m.engine_a_id, m.engine_b_id) for m in Matchup.objects.all()}
        self.assertEqual(len(pairs), 5)  # C(4,2)=6 minus 1 same-family pair
        self.assertNotIn((self.eng_prolix.pk, eng_prolix2.pk), pairs)
        self.assertIn((eng_solo_a.pk, eng_solo_b.pk), pairs)

        # Unchecked allows within-family pairings in gauntlet
        Matchup.objects.all().delete()
        g_url = '/admin/CSRL/matchup/create-gauntlet/'
        resp = self.client.post(g_url, {
            'rating_list': self.rlist.pk,
            'challenger': self.eng_prolix.pk,
            'opponents': [eng_prolix2.pk, self.eng_nebiyu.pk],
            'target_pairs': 10,
            'priority': 0,
            'book_offset': 0,
        })
        self.assertEqual(resp.status_code, 302)
        self.assertEqual(Matchup.objects.count(), 2)

        # Checked skips within-family opponent in gauntlet
        Matchup.objects.all().delete()
        resp = self.client.post(g_url, {
            'rating_list': self.rlist.pk,
            'challenger': self.eng_prolix.pk,
            'opponents': [eng_prolix2.pk, self.eng_nebiyu.pk],
            'target_pairs': 10,
            'priority': 0,
            'book_offset': 0,
            'skip_same_family': 'on',
        })
        self.assertEqual(resp.status_code, 302)
        self.assertEqual(Matchup.objects.count(), 1)
        self.assertEqual(Matchup.objects.first().engine_b_id, self.eng_nebiyu.pk)

    def test_real_ordo126_head2head_and_zero_sims_parsing(self):
        from CSRLWorker.recalc import parse_ordo_outputs

        ratings_126 = """
   # PLAYER             :  RATING  ERROR  POINTS  PLAYED   (%)
   1 Prolix 11/22/23    :  2653.1  239.6    38.0      40    95
   2 Tilted 22          :  2147.7  162.3    13.0      40    32
   3 Sjaak II 1.3.0     :  2100.0   ----     9.0      40    22

White advantage = 68.54 +/- 69.21
Draw rate (equal opponents) = 11.93 % +/- 6.15
"""
        h2h_126 = """Head to head statistics:

1) Prolix 11/22/23 2653.1 :     40 (+38,=0,-2),  95.0 %

   vs.                    :  games (  +, =, -),   (%) :    Diff,    SD, CFS (%)
   Tilted 22              :     20 ( 19, 0, 1),  95.0 :  +505.4, 112.6,  100.0
   Sjaak II 1.3.0         :     20 ( 19, 0, 1),  95.0 :  +553.1, 122.3,  100.0

2) Tilted 22       2147.7 :     40 (+11,=4,-25),  32.5 %

   vs.                    :  games (  +, =,  -),   (%) :    Diff,    SD, CFS (%)
   Prolix 11/22/23        :     20 (  1, 0, 19),   5.0 :  -505.4, 112.6,    0.0
   Sjaak II 1.3.0         :     20 ( 10, 4,  6),  60.0 :   +47.7,  82.8,   71.8

3) Sjaak II 1.3.0  2100.0 :     40 (+7,=4,-29),  22.5 %

   vs.                    :  games ( +, =,  -),   (%) :    Diff,    SD, CFS (%)
   Prolix 11/22/23        :     20 ( 1, 0, 19),   5.0 :  -553.1, 122.3,    0.0
   Tilted 22              :     20 ( 6, 4, 10),  40.0 :   -47.7,  82.8,   28.2
"""
        for parser in (build_ordo_payload, parse_ordo_outputs):
            payload = parser(ratings_126, h2h_126)
            self.assertEqual(len(payload['engines']), 3)
            p, t, s = payload['engines']
            self.assertEqual(p['record'], {'wins': 38, 'draws': 0, 'losses': 2})
            self.assertEqual(t['record'], {'wins': 11, 'draws': 4, 'losses': 25})
            self.assertEqual(s['record'], {'wins': 7, 'draws': 4, 'losses': 29})
            self.assertEqual(len(t['opponents']), 2)
            self.assertEqual(t['opponents'][1]['name'], 'Sjaak II 1.3.0')
            self.assertAlmostEqual(t['opponents'][1]['diff'], 47.7)

        # Also support Ordo output with 0 simulations (no SD / CFS / +/- columns)
        ratings_nosim = """
   # PLAYER          :  RATING  ERROR  POINTS  PLAYED   (%)
   1 Prolix 11/22/23 :  2653.1   ----    38.0      40    95
   2 Tilted 22       :  2147.7   ----    13.0      40    32

White advantage = 68.54
Draw rate (equal opponents) = 11.93 %
"""
        h2h_nosim = """
1) Prolix 11/22/23 2653.1 :     20 (+19,=0,-1),  95.0 %
   vs.                    :  games ( +, =, -), (%) :   Diff
   Tilted 22              :     20 (19, 0, 1), 95.0 : +505.4

2) Tilted 22       2147.7 :     20 (+1,=0,-19),  5.0 %
   vs.                    :  games ( +, =, -), (%) :   Diff
   Prolix 11/22/23        :     20 ( 1, 0,19),  5.0 : -505.4
"""
        for parser in (build_ordo_payload, parse_ordo_outputs):
            payload = parser(ratings_nosim, h2h_nosim)
            self.assertEqual(payload['white_advantage'], {'value': 68.54, 'error': 0.0})
            self.assertEqual(payload['draw_rate'], {'value': 11.93, 'error': 0.0})
            self.assertEqual(payload['engines'][0]['record'], {'wins': 19, 'draws': 0, 'losses': 1})
            self.assertEqual(payload['engines'][0]['opponents'][0]['sd'], 0.0)
            self.assertEqual(payload['engines'][0]['opponents'][0]['cfs'], 50.0)


class CSRLTagsTests(TestCase):
    databases = {'default', 'csrl'}

    def test_engine_tags_default_and_display(self):
        from django.urls import reverse
        from .admin import EngineAdminForm
        from .models import Engine, RatingEntry, RatingList
        from .ordo import serialize_rating_list_json

        eng = Engine.objects.create(name='FutureLLM', protocol=Engine.PROTOCOL_UCI)
        self.assertEqual(eng.tags, [])
        self.assertEqual(eng.tag_items, [])

        form = EngineAdminForm(
            data={'name': 'FutureLLM', 'slug': eng.slug, 'protocol': 'uci', 'options': '{}', 'platforms': '[]', 'artifacts': '{}', 'tags': [Engine.TAG_MAJOR_LLM, Engine.TAG_NOT_SELFGEN], 'active': 'on'},
            instance=eng,
        )
        self.assertTrue(form.is_valid(), form.errors)
        eng = form.save()
        self.assertEqual(eng.tags, ['major-llm', 'not-selfgen'])
        self.assertEqual([t['label'] for t in eng.tag_items], ['Major LLM', 'Not Selfgen'])

        rlist = RatingList.objects.create(name='Tag Test', slug='tag-test', is_default=False)
        RatingEntry.objects.create(
            rating_list=rlist, engine=eng, rank=1, rating=2500.0, error=20.0,
            points=5.0, played=10, pct=50.0, wins=5, draws=0, losses=5,
        )

        payload = serialize_rating_list_json(rlist)
        self.assertEqual(payload['engines'][0]['tags'], ['major-llm', 'not-selfgen'])

        resp = self.client.get(reverse('csrl:list', args=[rlist.slug]))
        self.assertEqual(resp.status_code, 200)
        self.assertContains(resp, 'Major LLM')
        self.assertContains(resp, 'Not Selfgen')
        self.assertContains(resp, 'badge-tag-major-llm')
        self.assertContains(resp, 'badge-tag-not-selfgen')

        resp_eng = self.client.get(reverse('csrl:engine', args=[rlist.slug, eng.slug]))
        self.assertEqual(resp_eng.status_code, 200)
        self.assertContains(resp_eng, 'Major LLM')
        self.assertContains(resp_eng, 'Not Selfgen')
