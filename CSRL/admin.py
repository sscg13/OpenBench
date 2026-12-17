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


class GauntletForm(forms.Form):
    rating_list = forms.ModelChoiceField(queryset=RatingList.objects.all())
    challenger = forms.ModelChoiceField(queryset=Engine.objects.filter(active=True))
    opponents = forms.ModelMultipleChoiceField(
        queryset=Engine.objects.filter(active=True),
        widget=forms.CheckboxSelectMultiple,
    )
    target_pairs = forms.IntegerField(min_value=1, initial=50, help_text='1 pair = 2 reversed-color games')
    priority = forms.IntegerField(initial=0)
    book_offset = forms.IntegerField(min_value=0, initial=0)


class RoundRobinForm(forms.Form):
    rating_list = forms.ModelChoiceField(queryset=RatingList.objects.all())
    engines = forms.ModelMultipleChoiceField(
        queryset=Engine.objects.filter(active=True),
        widget=forms.CheckboxSelectMultiple,
    )
    target_pairs = forms.IntegerField(min_value=1, initial=25, help_text='1 pair = 2 reversed-color games per pairing')
    priority = forms.IntegerField(initial=0)
    book_offset = forms.IntegerField(min_value=0, initial=0)


@admin.register(EngineFamily)
class EngineFamilyAdmin(admin.ModelAdmin):
    list_display = ('name', 'slug', 'author', 'repo_url')
    search_fields = ('name', 'author')
    prepopulated_fields = {'slug': ('name',)}


@admin.register(Engine)
class EngineAdmin(admin.ModelAdmin):
    list_display = ('name', 'family', 'protocol', 'platforms', 'active', 'release_date')
    list_filter = ('protocol', 'active', 'family')
    search_fields = ('name', 'family__name')
    prepopulated_fields = {'slug': ('name',)}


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
                opponents = [e for e in form.cleaned_data['opponents'] if e.pk != challenger.pk]
                created = 0
                for opp in opponents:
                    Matchup.objects.create(
                        rating_list=rlist,
                        engine_a=challenger,
                        engine_b=opp,
                        target_pairs=form.cleaned_data['target_pairs'],
                        priority=form.cleaned_data['priority'],
                        book_offset=form.cleaned_data['book_offset'],
                    )
                    created += 1
                messages.success(request, f'Created {created} gauntlet matchup(s) for {challenger.name}.')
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
                engines = list(form.cleaned_data['engines'])
                created = 0
                for eng_a, eng_b in combinations(engines, 2):
                    Matchup.objects.create(
                        rating_list=rlist,
                        engine_a=eng_a,
                        engine_b=eng_b,
                        target_pairs=form.cleaned_data['target_pairs'],
                        priority=form.cleaned_data['priority'],
                        book_offset=form.cleaned_data['book_offset'],
                    )
                    created += 1
                messages.success(request, f'Created {created} round-robin matchup(s).')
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
