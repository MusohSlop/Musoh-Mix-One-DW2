"""withlock.py CMD [ARG ...]: run CMD while holding <ledger>/cycle.lock (the hourly cycle's lock).

Guest proof runs share checkouts and outputs (wt/mainscratch, wt/main<r>, dw2-cache/main/rp_<r>, the SDK results the
region proof reads), so a manual proof chain must not overlap a cycle. Waits up to an hour for the lock (a lock older
than 90 minutes is stale, as in cycle.py). The child sees DW2_CYCLE_LOCK=1, so region_proof.py does not lock again.
"""
import os
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402

STALE = 5400


def held(lock):
    return lock.exists() and time.time() - lock.stat().st_mtime < STALE


def run_locked(argv, wait=3600):
    if os.environ.get('DW2_CYCLE_LOCK') == '1':
        return subprocess.call(argv)
    lock = C.ledger_dir() / 'cycle.lock'
    end = time.time() + wait
    while held(lock):
        if time.time() > end:
            print('withlock: cycle.lock held for over an hour; not running', flush=True)
            return 2
        time.sleep(30)
    lock.write_text(C.now())
    try:
        return subprocess.call(argv, env={**os.environ, 'DW2_CYCLE_LOCK': '1'})
    finally:
        lock.unlink(missing_ok=True)


if __name__ == '__main__':
    sys.exit(run_locked(sys.argv[1:]))
