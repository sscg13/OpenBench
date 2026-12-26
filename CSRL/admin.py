from itertools import combinations

from django import forms
from django.contrib import admin, messages
from django.shortcuts import redirect, render
from django.urls import path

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


class _BulkMatchupForm(forms.Form):
    rating_list = forms.ModelChoiceField(queryset=RatingList.objects.all())
    target_pairs = forms.IntegerField(min_value=1, initial=25, help_text='1 pair = 2 reversed-color games')
    priority = forms.IntegerField(initial=0)
    book_offset = forms.IntegerField(min_value=0, initial=0)
    skip_same_family = forms.BooleanField(
        required=False,
        initial=True,
        label='Skip within-family pairings',
        help_text='Skip matchups where both engines share the same EngineFamily',
    )


class GauntletForm(_BulkMatchupForm):
    target_pairs = forms.IntegerField(min_value=1, initial=50, help_text='1 pair = 2 reversed-color games')
    challenger = forms.ModelChoiceField(queryset=Engine.objects.filter(active=True))
    opponents = forms.ModelMultipleChoiceField(
        queryset=Engine.objects.filter(active=True),
        widget=forms.CheckboxSelectMultiple,
    )


class RoundRobinForm(_BulkMatchupForm):
    target_pairs = forms.IntegerField(min_value=1, initial=25, help_text='1 pair = 2 reversed-color games per pairing')
    engines = forms.ModelMultipleChoiceField(
        queryset=Engine.objects.filter(active=True),
        widget=forms.CheckboxSelectMultiple,
    )


def _same_family(eng_a, eng_b):
    return eng_a.family_id is not None and eng_a.family_id == eng_b.family_id


def _create_bulk_matchups(rlist, pairings, cleaned_data):
    skip_same = bool(cleaned_data.get('skip_same_family', True))
    created = 0
    skipped = 0
    for eng_a, eng_b in pairings:
        if eng_a.pk == eng_b.pk:
            continue
        if skip_same and _same_family(eng_a, eng_b):
            skipped += 1
            continue
        Matchup.objects.create(
            rating_list=rlist,
            engine_a=eng_a,
            engine_b=eng_b,
            target_pairs=cleaned_data['target_pairs'],
            priority=cleaned_data['priority'],
            book_offset=cleaned_data['book_offset'],
        )
        created += 1
    return created, skipped


@admin.register(EngineFamily)
class EngineFamilyAdmin(admin.ModelAdmin):
    list_display = ('name', 'slug', 'author', 'repo_url')
    search_fields = ('name', 'author')
    prepopulated_fields = {'slug': ('name',)}


class EngineAdminForm(forms.ModelForm):
    tags = forms.MultipleChoiceField(
        choices=Engine.TAG_CHOICES,
        widget=forms.CheckboxSelectMultiple,
        required=False,
        help_text='Optional COPE-style metadata tags shown alongside the engine name.',
    )

    class Meta:
        model = Engine
        fields = '__all__'

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        if self.instance and self.instance.pk and self.instance.tags:
            self.initial['tags'] = list(self.instance.tags)


@admin.register(Engine)
class EngineAdmin(admin.ModelAdmin):
    form = EngineAdminForm
    list_display = ('name', 'family', 'protocol', 'tags_display', 'platforms', 'active', 'release_date')
    list_filter = ('protocol', 'active', 'family')
    search_fields = ('name', 'family__name')
    prepopulated_fields = {'slug': ('name',)}

    @admin.display(description='Tags')
    def tags_display(self, obj):
        if not obj.tags:
            return ''
        return ', '.join(Engine.TAG_LABELS.get(t, t) for t in obj.tags)


@admin.register(RatingList)
class RatingListAdmin(admin.ModelAdmin):
    list_display = (
        'name', 'slug', 'time_control', 'hash_mb', 'book_name',
        'is_default', 'needs_recalc', 'last_recalc_at',
    )
    prepopulated_fields = {'slug': ('name',)}


@admin.register(Matchup)
class MatchupAdmin(admin.ModelAdmin):
    list_display = (
        'id', 'rating_list', 'engine_a', 'engine_b', 'status',
        'completed_pairs', 'target_pairs', 'wins_a', 'draws', 'wins_b', 'priority',
    )
    list_filter = ('status', 'rating_list')
    search_fields = ('engine_a__name', 'engine_b__name')
    actions = ['pause_matchups', 'resume_matchups']
    change_list_template = 'admin/csrl/matchup_changelist.html'

    @admin.action(description='Pause selected matchups')
    def pause_matchups(self, request, queryset):
        updated = queryset.exclude(status=Matchup.STATUS_FINISHED).update(status=Matchup.STATUS_PAUSED)
        self.message_user(request, f'Paused {updated} matchup(s).')

    @admin.action(description='Resume selected matchups')
    def resume_matchups(self, request, queryset):
        updated = queryset.filter(status=Matchup.STATUS_PAUSED).update(status=Matchup.STATUS_QUEUED)
        self.message_user(request, f'Resumed {updated} matchup(s).')

    def get_urls(self):
        urls = super().get_urls()
        custom = [
            path('create-gauntlet/', self.admin_site.admin_view(self.create_gauntlet_view), name='csrl_create_gauntlet'),
            path('create-round-robin/', self.admin_site.admin_view(self.create_rr_view), name='csrl_create_round_robin'),
        ]
        return custom + urls

    def create_gauntlet_view(self, request):
        if request.method == 'POST':
            form = GauntletForm(request.POST)
            if form.is_valid():
                rlist = form.cleaned_data['rating_list']
                challenger = form.cleaned_data['challenger']
                pairings = [(challenger, opp) for opp in form.cleaned_data['opponents']]
                created, skipped = _create_bulk_matchups(rlist, pairings, form.cleaned_data)
                msg = f'Created {created} gauntlet matchup(s) for {challenger.name}'
                if skipped:
                    msg += f' (skipped {skipped} within-family pairing(s))'
                messages.success(request, msg + '.')
                return redirect('admin:CSRL_matchup_changelist')
        else:
            form = GauntletForm()
        ctx = {
            **self.admin_site.each_context(request),
            'title': 'Create CSRL Gauntlet',
            'form': form,
            'submit_label': 'Queue Gauntlet Matchups',
        }
        return render(request, 'admin/csrl/bulk_matchup_form.html', ctx)

    def create_rr_view(self, request):
        if request.method == 'POST':
            form = RoundRobinForm(request.POST)
            if form.is_valid():
                rlist = form.cleaned_data['rating_list']
                pairings = combinations(form.cleaned_data['engines'], 2)
                created, skipped = _create_bulk_matchups(rlist, pairings, form.cleaned_data)
                msg = f'Created {created} round-robin matchup(s)'
                if skipped:
                    msg += f' (skipped {skipped} within-family pairing(s))'
                messages.success(request, msg + '.')
                return redirect('admin:CSRL_matchup_changelist')
        else:
            form = RoundRobinForm()
        ctx = {
            **self.admin_site.each_context(request),
            'title': 'Create CSRL Round-Robin',
            'form': form,
            'submit_label': 'Queue Round-Robin Matchups',
        }
        return render(request, 'admin/csrl/bulk_matchup_form.html', ctx)


@admin.register(Worker)
class WorkerAdmin(admin.ModelAdmin):
    list_display = ('name', 'platform', 'arch', 'concurrency', 'bench_nps', 'runner', 'games_completed', 'last_seen')
    list_filter = ('platform', 'runner')


@admin.register(WorkBatch)
class WorkBatchAdmin(admin.ModelAdmin):
    list_display = ('id', 'matchup', 'worker', 'start_pair_idx', 'pair_count', 'status', 'leased_at', 'expires_at')
    list_filter = ('status',)


@admin.register(Game)
class GameAdmin(admin.ModelAdmin):
    list_display = ('id', 'rating_list', 'white', 'black', 'result', 'termination', 'ply_count', 'worker_name', 'played_at')
    list_filter = ('rating_list', 'result', 'termination')
    search_fields = ('white__name', 'black__name', 'worker_name')
    raw_id_fields = ('matchup', 'batch')


@admin.register(RatingEntry)
class RatingEntryAdmin(admin.ModelAdmin):
    list_display = ('rating_list', 'rank', 'engine', 'rating', 'error', 'points', 'played', 'pct')
    list_filter = ('rating_list',)
    ordering = ('rating_list', 'rank')


@admin.register(HeadToHead)
class HeadToHeadAdmin(admin.ModelAdmin):
    list_display = ('rating_list', 'engine', 'opponent', 'games', 'wins', 'draws', 'losses', 'pct', 'diff', 'sd', 'cfs')
    list_filter = ('rating_list',)
    search_fields = ('engine__name', 'opponent__name')
