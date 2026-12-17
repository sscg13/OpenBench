from django.core.management.base import BaseCommand

from CSRL.models import RatingList
from CSRL.ordo import recalculate_rating_list


class Command(BaseCommand):
    help = 'Recalculate CSRL rating lists with Ordo (skips unchanged lists unless --force).'

    def add_arguments(self, parser):
        parser.add_argument('--list', dest='list_slug', default='', help='Only recalculate a specific rating list slug')
        parser.add_argument('--ordo', default='ordo', help='Path to ordo binary')
        parser.add_argument('--sims', type=int, default=100, help='Ordo error-bar simulations (-s)')
        parser.add_argument('--cpus', type=int, default=1, help='Ordo CPU threads (-n)')
        parser.add_argument('--force', action='store_true', help='Recalculate even if needs_recalc is False')

    def handle(self, *args, **options):
        qs = RatingList.objects.all()
        if options['list_slug']:
            qs = qs.filter(slug=options['list_slug'])
        if not options['force']:
            qs = qs.filter(needs_recalc=True)

        lists = list(qs)
        if not lists:
            self.stdout.write('No rating lists require recalculation.')
            return

        for rlist in lists:
            self.stdout.write(f'Recalculating {rlist.slug} ...')
            entries, h2h = recalculate_rating_list(
                rlist,
                ordo_bin=options['ordo'],
                sims=options['sims'],
                cpus=options['cpus'],
            )
            self.stdout.write(self.style.SUCCESS(
                f'Updated {rlist.slug}: {entries} ratings, {h2h} head-to-head rows.'
            ))
