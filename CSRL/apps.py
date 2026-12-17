from django.apps import AppConfig
from django.db.backends.signals import connection_created


def _configure_csrl_sqlite(sender, connection, **kwargs):
    if connection.alias != 'csrl' or connection.vendor != 'sqlite':
        return
    with connection.cursor() as cursor:
        cursor.execute('PRAGMA journal_mode=WAL;')
        cursor.execute('PRAGMA synchronous=NORMAL;')
        cursor.execute('PRAGMA busy_timeout=5000;')
        cursor.execute('PRAGMA foreign_keys=ON;')


class CSRLConfig(AppConfig):
    default_auto_field = 'django.db.models.AutoField'
    name = 'CSRL'
    verbose_name = 'CSRL Shatranj Ratings'

    def ready(self):
        connection_created.connect(_configure_csrl_sqlite, dispatch_uid='csrl_sqlite_pragmas')
