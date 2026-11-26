"""Watcher beside the hourly Windows task (registered 11-25). Exits (waking main) on trouble, a full-proof
request, a rollback, or a changed lane report. Runs cycle.py itself only when the task missed a cycle
(no cycle.log line for 90 minutes)."""
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LED = ROOT / '.git' / 'dw2-ledger'
LOG = LED / 'cycle.log'
REPORTS = [ROOT.parent / 'worktrees' / s / 'docs/local/round_reports' / f'{s}.md' for s in ('s2', 's3')]
WAKE = ('ALERT', 'ROLLED', 'full proof')


def lines():
    return LOG.read_text(encoding='utf-8').splitlines() if LOG.exists() else []


def mt():
    return {p.name: p.stat().st_mtime for p in REPORTS if p.exists()}


seen, rep0 = len(lines()), mt()
end = time.time() + 20 * 3600
while time.time() < end:
    time.sleep(300)
    if time.time() - LOG.stat().st_mtime > 5400:
        subprocess.run([sys.executable, '-B', 'docs/wf/cycle.py'], cwd=ROOT, capture_output=True, text=True,
                       timeout=5400)
    new = lines()[seen:]
    if not new:
        continue
    seen += len(new)
    print('\n'.join(new), flush=True)
    changed = [k for k, v in mt().items() if rep0.get(k) != v]
    if any(w in ln for ln in new for w in WAKE):
        print('WAKE: cycle line needs main', flush=True)
        break
    if changed:
        print('WAKE: lane reports changed: ' + ', '.join(changed), flush=True)
        break
