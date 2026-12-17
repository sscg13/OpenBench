import re

from django.core.management.base import BaseCommand, CommandError
from django.db import transaction

from CSRL.api import _compact_pgn
from CSRL.models import Engine, Game, RatingList

TAG_RE = re.compile(r'^\[(\w+)\s+"(.*)"\]\s*$')
VALID_RESULTS = {Game.RESULT_WHITE, Game.RESULT_BLACK, Game.RESULT_DRAW}


def iter_pgn_games(path):
    headers = {}
    lines = []
    in_moves = False
    with open(path, encoding='utf-8', errors='replace') as fh:
        for raw_line in fh:
            line = raw_line.strip()
            if not line:
                if headers and in_moves:
                    yield headers, '\n'.join(lines)
                    headers = {}
                    lines = []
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
        if headers:
            yield headers, '\n'.join(lines)


class Command(BaseCommand):
    help = 'Bulk-import historical PGN games into a CSRL RatingList (stores metadata only by default).'

    def add_arguments(self, parser):
        parser.add_argument('pgn_path', help='Path to PGN file')
        parser.add_argument('--list', dest='list_slug', required=True, help='Target RatingList slug')
        parser.add_argument(
            '--store-pgn',
            choices=['none', 'compact', 'full'],
            default='none',
            help='Whether to store gzipped PGNs in SQLite (default: none for PythonAnywhere free)',
        )
        parser.add_argument('--create-engines', action='store_true', help='Auto-create missing Engine rows')
        parser.add_argument('--batch-size', type=int, default=1000, help='DB bulk_create chunk size')

    def handle(self, *args, **options):
        rlist = RatingList.objects.filter(slug=options['list_slug']).first()
        if rlist is None:
            raise CommandError(f'RatingList {options["list_slug"]!r} does not exist')

        engines = {e.name: e for e in Engine.objects.all()}
        store_mode = options['store_pgn']
        batch_size = max(1, options['batch_size'])

        buffer = []
        imported = 0
        skipped = 0

        def flush():
            nonlocal imported
            if not buffer:
                return
            with transaction.atomic(using='csrl'):
                Game.objects.bulk_create(buffer)
            imported += len(buffer)
            buffer.clear()

        for headers, raw_pgn in iter_pgn_games(options['pgn_path']):
            white_name = (headers.get('White') or '').strip()
            black_name = (headers.get('Black') or '').strip()
            result = (headers.get('Result') or '').strip()
            if not white_name or not black_name or result not in VALID_RESULTS:
                skipped += 1
                continue

            white = engines.get(white_name)
            if white is None and options['create_engines']:
                white = Engine.objects.create(name=white_name)
                engines[white_name] = white
            black = engines.get(black_name)
            if black is None and options['create_engines']:
                black = Engine.objects.create(name=black_name)
                engines[black_name] = black
            if white is None or black is None:
                skipped += 1
                continue

            ply_str = headers.get('PlyCount')
            ply_count = int(ply_str) if ply_str and ply_str.isdigit() else None
            termination = (headers.get('Termination') or '')[:32]

            obj = Game(
                rating_list=rlist,
                white=white,
                black=black,
                result=result,
                termination=termination,
                ply_count=ply_count,
                worker_name='import',
            )
            if store_mode == 'full':
                obj.set_pgn(raw_pgn)
            elif store_mode == 'compact':
                obj.set_pgn(_compact_pgn(raw_pgn))

            buffer.append(obj)
            if len(buffer) >= batch_size:
                flush()

        flush()
        if imported > 0:
            rlist.needs_recalc = True
            rlist.save(update_fields=['needs_recalc'])

        self.stdout.write(self.style.SUCCESS(
            f'Imported {imported} games into {rlist.slug} (skipped {skipped}).'
        ))
