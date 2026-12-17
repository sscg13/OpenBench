from django.urls import path

from . import api, views

app_name = 'csrl'

urlpatterns = [
    # Public pages
    path('', views.ratings_view, name='home'),
    path('queue/', views.queue_view, name='queue'),
    path('list/<slug:slug>/', views.ratings_view, name='list'),
    path('list/<slug:slug>/engine/<slug:engine_slug>/', views.engine_view, name='engine'),
    path('list/<slug:slug>/family/<slug:family_slug>/', views.family_view, name='family'),
    path('game/<int:game_id>/pgn/', views.game_pgn_download, name='game_pgn'),

    # Public JSON feed
    path('api/ratings/data.json', api.ratings_data_json, name='api_data_default'),
    path('api/ratings/<slug:slug>/data.json', api.ratings_data_json, name='api_data_list'),

    # Worker & offloaded Ordo endpoints (token-authenticated)
    path('api/worker/register/', api.worker_register, name='api_worker_register'),
    path('api/work/claim/', api.work_claim, name='api_work_claim'),
    path('api/work/heartbeat/', api.work_heartbeat, name='api_work_heartbeat'),
    path('api/work/submit/', api.work_submit, name='api_work_submit'),
    path('api/ratings/<slug:slug>/export/', api.ratings_export, name='api_ratings_export'),
    path('api/ratings/<slug:slug>/publish/', api.ratings_publish, name='api_ratings_publish'),
]
