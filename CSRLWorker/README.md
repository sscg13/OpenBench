# CSRL Worker & Deployment Guide (PythonAnywhere Free Friendly)

`CSRL` lives as a cleanly isolated sibling Django app mounted at `/csrl/` inside the OpenBench project, backed by its own SQLite database (`csrl.sqlite3`).

## 1. PythonAnywhere Server Setup

1. **Environment variables** (set in your PythonAnywhere WSGI file before `get_wsgi_application()`):
   ```python
   os.environ['CSRL_WORKER_TOKEN'] = 'pick-a-long-random-secret'
   os.environ['CSRL_STORE_PGN'] = 'none'  # Keeps PythonAnywhere's 512MB quota tiny
   ```
   *(Valid `CSRL_STORE_PGN` modes: `none`, `compact` (strips eval/PV comments + gzip), `full`.)*

2. **Initialize the isolated CSRL database:**
   ```bash
   python manage.py migrate --database=csrl
   ```

3. **Static files mapping (PythonAnywhere Web tab):**
   Add a static files entry:
   - URL: `/static/csrl/`
   - Directory: `/home/<username>/OpenBench/CSRL/static/csrl`

4. **(Optional) Import your existing `data.json` and historical PGNs:**
   ```bash
   python manage.py csrl_import_data_json /path/to/data.json
   python manage.py csrl_import_pgn /path/to/all_games.pgn --list 1m-1s --create-engines --store-pgn none
   ```

## 2. Running a Worker on Your Own Machines

Each worker saves **full PGNs locally** under `CSRLWorker/pgns/<list>/matchup_<id>.pgn` while uploading compact results to the server.

```bash
python CSRLWorker/worker.py \
    --server https://<username>.pythonanywhere.com \
    --token YOUR_CSRL_WORKER_TOKEN \
    --name desktop-win \
    --concurrency 4 \
    --cutechess /path/to/cutechess-cli \
    --local-engines local_engines.json \
    --auto-recalc --ordo /path/to/ordo --recalc-sims 200 --recalc-cpus 4
```

### Quick `local_engines.json` Example (Optional)
If you already have your Shatranj engine binaries on disk and don't want to upload zips right away, map engine slugs (or exact engine names) to local paths:

```json
{
  "prolix-01-04-26": "C:/engines/prolix.exe",
  "nebiyu-1-6": {"exe": "C:/engines/nebiyu.exe", "dir": "C:/engines/nebiyu"}
}
```

## 3. Offloaded Ordo Recalculation (Zero PythonAnywhere CPU Cost)

PythonAnywhere Free only provides 100 CPU-seconds/day in consoles/tasks. Run Ordo locally on your fast PC instead (either via `worker.py --auto-recalc` or manually):

```bash
python CSRLWorker/recalc.py \
    --server https://<username>.pythonanywhere.com \
    --token YOUR_CSRL_WORKER_TOKEN \
    --list 1m-1s \
    --ordo /path/to/ordo \
    --sims 1000 \
    --cpus 4
```
