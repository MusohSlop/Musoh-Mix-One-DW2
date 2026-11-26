"""cycle.py: main's merge cycle without a Claude session (Windows scheduled task, layout of 11-25).

  python -B docs/wf/cycle.py           one cycle: VM check, merge recorded tips, rebuild the queue, checks
  python -B docs/wf/cycle.py --check   the checks only (nothing is merged, pruned or committed)

A cycle runs merge_all.py, commits a rebuilt queue when something merged, and checks the guest (inodes, SSH),
F: free space, and the age of each owner's last ledger event. After merges that changed a build input it runs the
region proof (docs/wf/region_proof.py, about 7 min per region) and fast-forwards main to the status/<region> refresh
commit when the region-exact set grew; a lost region-exact function is an alert. Trouble is written to <ledger>/ALERT.txt (removed
again by the next clean cycle) and the exit code is 1. Every run adds a line to <ledger>/cycle.log. Header, tool
and re-profile work, full proofs and the proof base stay with main's session.
"""
import argparse
import json
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import region_proof as RP  # noqa: E402
import vm  # noqa: E402

OWNERS = ('s2', 's3', 's4', 's5')
STALL_HOURS = 6
INODE_PRUNE = 80            # percent used
INODE_ALERT = 90
DISK_ALERT_GB = 10
FULL_PROOF_AT = 60          # sidecars changed since the proof base before main should run a full proof


def py(*args):
    return subprocess.run([sys.executable, '-B', *args], cwd=C.ROOT, capture_output=True, text=True, timeout=3600)


def guest(cmd):
    """Guest stdout, or None when the VM does not answer or the command fails."""
    try:
        r = vm.run(cmd, check=False, timeout=90)
    except subprocess.TimeoutExpired:
        return None
    return r.stdout.strip() if r.returncode == 0 else None


def start_guest():
    script = C.main_root().parent / 'local-runtime' / 'Start-Dw2BuildGuest.ps1'
    subprocess.run(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', str(script)],
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=120)
    for _ in range(8):
        time.sleep(15)
        if guest('true') is not None:
            return True
    return False


def inodes():
    return int(guest('df --output=ipcent / | tail -1 | tr -dc 0-9') or 0)


def cycle(act, alerts, notes):
    led = C.ledger_dir()
    up = guest('true') is not None
    pending = 'no new tips' not in py('docs/wf/merge_all.py', '--dry').stdout
    if not up and pending and act:               # never boot the VM when there is nothing to merge
        up = start_guest()
        notes.append('guest started' if up else 'guest did not start')
    if not up and pending:
        alerts.append('build VM does not answer on SSH and tips wait to be merged')
    elif not up:
        notes.append('build VM is off, nothing to merge')
    else:
        used = inodes()
        if used >= INODE_PRUNE and act:
            guest('find ~/wt-runs -mindepth 2 -maxdepth 2 -type d -mmin +180 -exec rm -rf {} +')
            used = inodes()
            notes.append(f'pruned wt-runs directories older than 3 h, inodes now {used}%')
        if used >= INODE_ALERT:
            alerts.append(f'guest inodes at {used}%')
    if up and act:
        if C.git('branch', '--show-current') != 'main':
            alerts.append('the root checkout is not on main; nothing merged')
        elif C.git('status', '--porcelain', '--untracked-files=no'):
            notes.append('main has uncommitted work; merge skipped')
        else:
            before = C.git('rev-parse', 'HEAD')
            r = py('docs/wf/merge_all.py')
            out = (r.stdout + r.stderr).strip()
            notes.extend([x for x in out.splitlines() if x.startswith(('merged', 'ROLLED', 'no new'))][:6])
            if r.returncode:
                alerts.append('merge_all.py failed: ' + out[-600:])
            if C.git('rev-parse', 'HEAD') != before:
                q = py('docs/wf/queue.py')
                if q.returncode:
                    alerts.append('queue.py failed: ' + (q.stdout + q.stderr)[-300:])
                elif C.git('status', '--porcelain', '--', 'docs/census'):
                    C.git('add', 'docs/census')
                    C.git('commit', '-q', '-m', 'Rebuild queue (' + C.status_line().split(' | ')[0] + ')')
                    notes.append('queue rebuilt')
            regs = sorted(p.name for p in (C.ROOT / 'config' / 'regions').glob('*')
                          if (C.ROOT / 'status' / p.name / 'ledger.json').exists())
            for reg in regs:
                if C.git('status', '--porcelain', '--untracked-files=no'):
                    break
                if RP.needs_proof(reg):
                    ok, ln = RP.prove(reg, commit=True)
                    (notes if ok else alerts).append(ln)
    base = json.loads((led / 'proof_base.json').read_text())
    changed = [f for f in C.git('diff', '--name-only', base['commit'], 'main', '--', 'src').splitlines()
               if f.endswith('.unit.json')]
    if len(changed) >= FULL_PROOF_AT:
        notes.append(f'{len(changed)} units changed since the proof base: main should run a full proof')
    free = shutil.disk_usage(C.ROOT).free / 2**30
    if free < DISK_ALERT_GB:
        alerts.append(f'only {free:.0f} GB free on the repo drive')
    last = {}
    for e in C.read_jsonl('events.jsonl') + C.read_jsonl('gates.jsonl'):
        last[e['s']] = max(last.get(e['s'], ''), e['t'])
    quiet = [f'{s} {C.age_hours(last[s]):.0f} h' for s in OWNERS if s in last and C.age_hours(last[s]) > STALL_HOURS
             and C.age_hours(last[s]) < 72]
    if quiet:
        notes.append('no ledger event from ' + ', '.join(quiet))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true')
    act = not ap.parse_args().check
    led = C.ledger_dir()
    lock = led / 'cycle.lock'
    if act:
        if lock.exists() and time.time() - lock.stat().st_mtime < 5400:
            print('another cycle holds cycle.lock')
            return 0
        lock.write_text(C.now())
    alerts, notes = [], []
    try:
        cycle(act, alerts, notes)
    except (Exception, SystemExit) as ex:        # a scheduled run has nobody to read a traceback
        alerts.append(f'{type(ex).__name__}: {ex}'[:600])
    finally:
        if act:
            lock.unlink(missing_ok=True)
    line = ' | '.join([C.now(), C.status_line(), 'ALERT ' + '; '.join(alerts) if alerts else 'ok'] + notes)
    line = ' '.join(line.split())
    print(line)
    if act:
        with open(led / 'cycle.log', 'a', encoding='utf-8') as f:
            f.write(line + '\n')
        if alerts:
            (led / 'ALERT.txt').write_text(line + '\n', encoding='utf-8')
        else:
            (led / 'ALERT.txt').unlink(missing_ok=True)
    return 1 if alerts else 0


if __name__ == '__main__':
    sys.exit(main())
