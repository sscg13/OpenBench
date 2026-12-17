from django.core.management.base import BaseCommand
from django.db import connections

from CSRL.models import Game


class Command(BaseCommand):
    help = 'Clear stored pgn_gz blobs from older CSRL games to save disk space (keeps all WDL results).'

    def add_arguments(self, parser):
        parser.add_argument('--keep-latest', type=int, default=0, help='Keep PGNs for the newest N games')
        parser.add_argument('--vacuum', action='store_true', help='Run SQLite VACUUM after pruning')

    def handle(self, *args, **options):
        keep = max(0, options['keep_latest'])
        qs = Game.objects.exclude(pgn_gz__isnull=True)
        if keep > 0:
            keep_ids = list(qs.order_by('-played_at', '-id').values_list('id', flat=True)[:keep])
            qs = qs.exclude(id__in=keep_ids)

        cleared = qs.update(pgn_gz=None)
        self.stdout.write(f'Cleared stored PGNs from {cleared} game(s).')

        if options['vacuum']:
            with connections['csrl'].cursor() as cursor:
                cursor.execute('VACUUM;')
            self.stdout.write(self.style.SUCCESS('VACUUM completed on csrl.sqlite3.'))
