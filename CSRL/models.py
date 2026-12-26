import gzip

from django.db import models
from django.utils import timezone
from django.utils.text import slugify


def unique_slug(model_cls, value, instance_pk=None):
    base = slugify(value) or 'item'
    slug = base
    idx = 2
    qs = model_cls.objects.all()
    if instance_pk is not None:
        qs = qs.exclude(pk=instance_pk)
    while qs.filter(slug=slug).exists():
        slug = f'{base}-{idx}'
        idx += 1
    return slug


class EngineFamily(models.Model):
    name = models.CharField(max_length=128, unique=True)
    slug = models.SlugField(max_length=140, unique=True, blank=True)
    author = models.CharField(max_length=128, blank=True)
    repo_url = models.URLField(max_length=512, blank=True)
    notes = models.TextField(blank=True)

    class Meta:
        ordering = ['name']
        verbose_name_plural = 'Engine families'

    def save(self, *args, **kwargs):
        if not self.slug:
            self.slug = unique_slug(EngineFamily, self.name, self.pk)
        super().save(*args, **kwargs)

    def __str__(self):
        return self.name


class Engine(models.Model):
    PROTOCOL_UCI = 'uci'
    PROTOCOL_XBOARD = 'xboard'
    PROTOCOL_CHOICES = [
        (PROTOCOL_UCI, 'UCI'),
        (PROTOCOL_XBOARD, 'XBoard / CECP'),
    ]

    TAG_MAJOR_LLM = 'major-llm'
    TAG_NOT_SELFGEN = 'not-selfgen'
    TAG_CHOICES = [
        (TAG_MAJOR_LLM, 'Major LLM'),
        (TAG_NOT_SELFGEN, 'Not Selfgen'),
    ]
    TAG_LABELS = dict(TAG_CHOICES)
    TAG_DESCRIPTIONS = {
        TAG_MAJOR_LLM: 'Significant portion of engine design or code was produced by an LLM.',
        TAG_NOT_SELFGEN: 'Evaluation/weights were trained on data not solely generated via self-play.',
    }

    family = models.ForeignKey(
        EngineFamily, null=True, blank=True, on_delete=models.SET_NULL, related_name='engines'
    )
    name = models.CharField(max_length=128, unique=True)
    slug = models.SlugField(max_length=140, unique=True, blank=True)
    protocol = models.CharField(max_length=16, choices=PROTOCOL_CHOICES, default=PROTOCOL_UCI)
    # Protocol options passed to cutechess/fastshatranj, e.g. {"UCI_Variant": "shatranj", "EvalFile": "..."}
    options = models.JSONField(default=dict, blank=True)
    # Extra CLI args passed to the engine process itself (space-separated)
    extra_args = models.CharField(max_length=256, blank=True)
    # Supported OS keys, e.g. ["windows", "linux"]. Empty means any platform.
    platforms = models.JSONField(default=list, blank=True)
    # Per-platform artifact specs:
    # {
    #   "windows": {"url": "...", "sha256": "...", "exe": "engine.exe"},
    #   "linux":   {"url": "...", "sha256": "...", "exe": "engine"},
    #   "files":   [{"url": "...", "sha256": "...", "name": "net.nnue"}]
    # }
    artifacts = models.JSONField(default=dict, blank=True)
    # Optional COPE-style metadata tags, e.g. ["major-llm", "not-selfgen"]
    tags = models.JSONField(default=list, blank=True)
    active = models.BooleanField(default=True)
    release_date = models.DateField(null=True, blank=True)
    notes = models.TextField(blank=True)
    created_at = models.DateTimeField(auto_now_add=True)

    class Meta:
        ordering = ['name']

    def save(self, *args, **kwargs):
        if not self.slug:
            self.slug = unique_slug(Engine, self.name, self.pk)
        super().save(*args, **kwargs)

    @property
    def tag_items(self):
        return [
            {
                'key': t,
                'label': self.TAG_LABELS.get(t, t),
                'description': self.TAG_DESCRIPTIONS.get(t, ''),
            }
            for t in (self.tags or [])
        ]

    def supports_platform(self, platform_name):
        if not self.platforms:
            return True
        return platform_name.lower() in [p.lower() for p in self.platforms]

    def __str__(self):
        return self.name


class RatingList(models.Model):
    name = models.CharField(max_length=128, unique=True)
    slug = models.SlugField(max_length=140, unique=True, blank=True)
    description = models.TextField(blank=True)
    time_control = models.CharField(max_length=64, default='60+1')
    hash_mb = models.PositiveIntegerField(default=128)
    threads = models.PositiveIntegerField(default=1)
    book_name = models.CharField(max_length=128, default='shatranj_dfrs.epd')
    book_url = models.URLField(
        max_length=512,
        blank=True,
        default='https://raw.githubusercontent.com/sscg13/Prolix-tools/main/books/shatranj_dfrs.epd.zip',
    )
    book_sha256 = models.CharField(max_length=64, blank=True)
    # Optional cutechess adjudication settings, e.g.:
    # {"draw_movenumber": 40, "draw_movecount": 8, "draw_score": 10, "resign_movecount": 4, "resign_score": 800}
    adjudication = models.JSONField(default=dict, blank=True)
    anchor_engine = models.ForeignKey(
        Engine, null=True, blank=True, on_delete=models.SET_NULL, related_name='anchored_lists'
    )
    anchor_elo = models.FloatField(default=2000.0)
    # Reference NPS from pinned reference engine bench. 0 disables hardware clock scaling.
    reference_nps = models.BigIntegerField(default=0)
    default_batch_pairs = models.PositiveIntegerField(default=4)
    is_default = models.BooleanField(default=False)
    needs_recalc = models.BooleanField(default=False)
    last_recalc_at = models.DateTimeField(null=True, blank=True)
    white_advantage = models.FloatField(null=True, blank=True)
    white_advantage_error = models.FloatField(null=True, blank=True)
    draw_rate = models.FloatField(null=True, blank=True)
    draw_rate_error = models.FloatField(null=True, blank=True)

    class Meta:
        ordering = ['-is_default', 'name']

    def save(self, *args, **kwargs):
        if not self.slug:
            self.slug = unique_slug(RatingList, self.name, self.pk)
        super().save(*args, **kwargs)

    def __str__(self):
        return f'{self.name} ({self.time_control})'


class Matchup(models.Model):
    STATUS_QUEUED = 'queued'
    STATUS_RUNNING = 'running'
    STATUS_PAUSED = 'paused'
    STATUS_FINISHED = 'finished'
    STATUS_CHOICES = [
        (STATUS_QUEUED, 'Queued'),
        (STATUS_RUNNING, 'Running'),
        (STATUS_PAUSED, 'Paused'),
        (STATUS_FINISHED, 'Finished'),
    ]

    rating_list = models.ForeignKey(RatingList, on_delete=models.CASCADE, related_name='matchups')
    engine_a = models.ForeignKey(Engine, on_delete=models.PROTECT, related_name='matchups_as_a')
    engine_b = models.ForeignKey(Engine, on_delete=models.PROTECT, related_name='matchups_as_b')
    # Each pair = 2 reversed-color games from the same opening line
    target_pairs = models.PositiveIntegerField(default=50)
    completed_pairs = models.PositiveIntegerField(default=0)
    next_pair_idx = models.PositiveIntegerField(default=0)
    book_offset = models.PositiveIntegerField(default=0)
    batch_pairs = models.PositiveIntegerField(null=True, blank=True)
    priority = models.IntegerField(default=0)
    status = models.CharField(max_length=16, choices=STATUS_CHOICES, default=STATUS_QUEUED, db_index=True)
    wins_a = models.PositiveIntegerField(default=0)
    draws = models.PositiveIntegerField(default=0)
    wins_b = models.PositiveIntegerField(default=0)
    created_at = models.DateTimeField(auto_now_add=True)
    updated_at = models.DateTimeField(auto_now=True)

    class Meta:
        ordering = ['-priority', 'created_at', 'id']
        indexes = [
            models.Index(fields=['status', '-priority', 'id']),
        ]

    @property
    def target_games(self):
        return self.target_pairs * 2

    @property
    def completed_games(self):
        return self.wins_a + self.draws + self.wins_b

    @property
    def progress_pct(self):
        if self.target_pairs == 0:
            return 100.0
        return min(100.0, 100.0 * self.completed_pairs / self.target_pairs)

    @property
    def effective_batch_pairs(self):
        return self.batch_pairs or self.rating_list.default_batch_pairs or 4

    def __str__(self):
        return f'[{self.rating_list.slug}] {self.engine_a.name} vs {self.engine_b.name} ({self.completed_pairs}/{self.target_pairs} pairs)'


class Worker(models.Model):
    name = models.CharField(max_length=128, unique=True)
    platform = models.CharField(max_length=32, default='linux')
    arch = models.CharField(max_length=32, blank=True)
    concurrency = models.PositiveIntegerField(default=1)
    bench_nps = models.BigIntegerField(default=0)
    runner = models.CharField(max_length=32, default='cutechess')
    last_seen = models.DateTimeField(default=timezone.now)
    games_completed = models.PositiveIntegerField(default=0)
    status_note = models.CharField(max_length=256, blank=True)

    class Meta:
        ordering = ['-last_seen', 'name']

    @property
    def is_online(self):
        return (timezone.now() - self.last_seen).total_seconds() < 600

    def __str__(self):
        return f'{self.name} ({self.platform})'


class WorkBatch(models.Model):
    STATUS_LEASED = 'leased'
    STATUS_DONE = 'done'
    STATUS_EXPIRED = 'expired'
    STATUS_CHOICES = [
        (STATUS_LEASED, 'Leased'),
        (STATUS_DONE, 'Done'),
        (STATUS_EXPIRED, 'Expired'),
    ]

    matchup = models.ForeignKey(Matchup, on_delete=models.CASCADE, related_name='batches')
    worker = models.ForeignKey(Worker, null=True, blank=True, on_delete=models.SET_NULL, related_name='batches')
    start_pair_idx = models.PositiveIntegerField()
    pair_count = models.PositiveIntegerField()
    status = models.CharField(max_length=16, choices=STATUS_CHOICES, default=STATUS_LEASED, db_index=True)
    leased_at = models.DateTimeField(default=timezone.now)
    expires_at = models.DateTimeField()
    completed_at = models.DateTimeField(null=True, blank=True)

    class Meta:
        ordering = ['-leased_at', '-id']
        indexes = [
            models.Index(fields=['matchup', 'status', 'expires_at']),
        ]

    def __str__(self):
        return f'Batch #{self.id} ({self.matchup_id}: pairs {self.start_pair_idx}..{self.start_pair_idx + self.pair_count - 1})'


class Game(models.Model):
    RESULT_WHITE = '1-0'
    RESULT_BLACK = '0-1'
    RESULT_DRAW = '1/2-1/2'
    RESULT_CHOICES = [
        (RESULT_WHITE, '1-0'),
        (RESULT_BLACK, '0-1'),
        (RESULT_DRAW, '1/2-1/2'),
    ]

    rating_list = models.ForeignKey(RatingList, on_delete=models.CASCADE, related_name='games')
    matchup = models.ForeignKey(Matchup, null=True, blank=True, on_delete=models.SET_NULL, related_name='games')
    batch = models.ForeignKey(WorkBatch, null=True, blank=True, on_delete=models.SET_NULL, related_name='games')
    pair_idx = models.IntegerField(null=True, blank=True)
    game_in_pair = models.SmallIntegerField(default=0)
    white = models.ForeignKey(Engine, on_delete=models.PROTECT, related_name='games_as_white')
    black = models.ForeignKey(Engine, on_delete=models.PROTECT, related_name='games_as_black')
    result = models.CharField(max_length=8, choices=RESULT_CHOICES)
    termination = models.CharField(max_length=32, blank=True)
    ply_count = models.PositiveIntegerField(null=True, blank=True)
    # Optional gzipped PGN; stays NULL when CSRL_STORE_PGN='none' (PythonAnywhere free default)
    pgn_gz = models.BinaryField(null=True, blank=True)
    worker_name = models.CharField(max_length=128, blank=True)
    played_at = models.DateTimeField(default=timezone.now, db_index=True)

    class Meta:
        ordering = ['-played_at', '-id']
        indexes = [
            models.Index(fields=['rating_list', 'white', 'black']),
            models.Index(fields=['rating_list', '-played_at']),
        ]

    def set_pgn(self, pgn_text):
        if pgn_text:
            self.pgn_gz = gzip.compress(pgn_text.encode('utf-8'), compresslevel=6)
        else:
            self.pgn_gz = None

    def get_pgn(self):
        if not self.pgn_gz:
            return ''
        return gzip.decompress(bytes(self.pgn_gz)).decode('utf-8', errors='replace')

    def __str__(self):
        return f'{self.white.name} vs {self.black.name}: {self.result}'


class RatingEntry(models.Model):
    rating_list = models.ForeignKey(RatingList, on_delete=models.CASCADE, related_name='entries')
    engine = models.ForeignKey(Engine, on_delete=models.CASCADE, related_name='rating_entries')
    rank = models.PositiveIntegerField()
    rating = models.FloatField()
    error = models.FloatField(null=True, blank=True)
    points = models.FloatField()
    played = models.PositiveIntegerField()
    pct = models.FloatField()
    wins = models.PositiveIntegerField(default=0)
    draws = models.PositiveIntegerField(default=0)
    losses = models.PositiveIntegerField(default=0)

    class Meta:
        ordering = ['rank', 'id']
        unique_together = [('rating_list', 'engine')]

    def __str__(self):
        return f'#{self.rank} {self.engine.name} ({self.rating:.1f})'


class HeadToHead(models.Model):
    rating_list = models.ForeignKey(RatingList, on_delete=models.CASCADE, related_name='h2h_entries')
    engine = models.ForeignKey(Engine, on_delete=models.CASCADE, related_name='h2h_as_engine')
    opponent = models.ForeignKey(Engine, on_delete=models.CASCADE, related_name='h2h_as_opponent')
    games = models.PositiveIntegerField(default=0)
    wins = models.PositiveIntegerField(default=0)
    draws = models.PositiveIntegerField(default=0)
    losses = models.PositiveIntegerField(default=0)
    pct = models.FloatField(default=0.0)
    diff = models.FloatField(default=0.0)
    sd = models.FloatField(default=0.0)
    cfs = models.FloatField(default=50.0)

    class Meta:
        ordering = ['-diff', 'opponent__name']
        unique_together = [('rating_list', 'engine', 'opponent')]

    def __str__(self):
        return f'{self.engine.name} vs {self.opponent.name} ({self.games}g)'
