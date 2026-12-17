import json

from django.core.management.base import BaseCommand

from CSRL.models import Engine, EngineFamily, RatingList
from CSRL.ordo import apply_ordo_payload

DEFAULT_FAMILY_PREFIXES = [
    ('Tilted', ('Tilted ',)),
    ('Prolix', ('Prolix ',)),
    ('Oranj / Stormphranj', ('Oranj ', 'Stormphranj ')),
    ('Fairy-Stockfish / Shatranj-Stockfish', ('Fairy-Stockfish ', 'Shatranj-Stockfish ')),
    ('Sjaak II', ('Sjaak II ',)),
    ('Nebiyu', ('Nebiyu ',)),
    ('Dabbaba', ('Dabbaba ',)),
]

XBOARD_PREFIXES = ('Nebiyu', 'Dabbaba', 'ShaMax', 'Pulsar', 'Sjaak II')


class Command(BaseCommand):
    help = 'Import an existing CSRL data.json snapshot (engines, families, ratings, head-to-head).'

    def add_arguments(self, parser):
        parser.add_argument('json_path', help='Path to data.json')
        parser.add_argument('--list-name', default='CSRL 1m+1s', help='RatingList name')
        parser.add_argument('--list-slug', default='1m-1s', help='RatingList slug')
        parser.add_argument('--tc', default='60+1', help='Time control string')
        parser.add_argument('--hash-mb', type=int, default=128, help='Hash size in MB')

    def handle(self, *args, **options):
        with open(options['json_path'], encoding='utf-8') as fh:
            payload = json.load(fh)

        rlist, created = RatingList.objects.get_or_create(
            slug=options['list_slug'],
            defaults={
                'name': options['list_name'],
                'time_control': options['tc'],
                'hash_mb': options['hash_mb'],
                'is_default': not RatingList.objects.filter(is_default=True).exists(),
            },
        )
        if created:
            self.stdout.write(f'Created rating list {rlist.name} ({rlist.slug})')

        families = {}
        for fam_name, _ in DEFAULT_FAMILY_PREFIXES:
            fam, _ = EngineFamily.objects.get_or_create(name=fam_name)
            families[fam_name] = fam

        def detect_family(engine_name):
            for fam_name, prefixes in DEFAULT_FAMILY_PREFIXES:
                if any(engine_name.startswith(p) for p in prefixes):
                    return families[fam_name]
            return None

        def detect_protocol(engine_name):
            if any(engine_name.startswith(p) for p in XBOARD_PREFIXES):
                return Engine.PROTOCOL_XBOARD
            return Engine.PROTOCOL_UCI

        all_names = set()
        for eng in payload.get('engines') or []:
            all_names.add(eng['name'])
            for opp in eng.get('opponents') or []:
                all_names.add(opp['name'])

        created_engines = 0
        for name in sorted(all_names):
            _, was_created = Engine.objects.get_or_create(
                name=name,
                defaults={
                    'family': detect_family(name),
                    'protocol': detect_protocol(name),
                },
            )
            if was_created:
                created_engines += 1

        entries, h2h = apply_ordo_payload(rlist, payload, create_missing_engines=True)
        if rlist.anchor_engine_id is None:
            anchor = Engine.objects.filter(name='Sjaak II 1.3.0').first()
            if anchor is not None:
                rlist.anchor_engine = anchor
                rlist.anchor_elo = 2093.0
                rlist.save(update_fields=['anchor_engine', 'anchor_elo'])
        self.stdout.write(self.style.SUCCESS(
            f'Imported {created_engines} new engines, {entries} ratings, and {h2h} head-to-head rows into {rlist.slug}.'
        ))
