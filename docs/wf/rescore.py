"""rescore.py: score queued functions whose recorded profile no exact same-TU unit uses, under the
profiles they are allowed to use (decision 4), and write docs/census/rescore_MMDD.tsv.

  python -B docs/wf/rescore.py start [--jobs 2]   build the job list, start the guest run (nice 19) and return
  python -B docs/wf/rescore.py collect            fetch results, write the tsv, print profile-blocked rows

The guest compiles main's source of each row (checkout ~/wt/rescore) under every allowed profile and
scores it with tools/diff.py. queue.py reads the newest rescore file: a row's score becomes its best
allowed-profile score, and the queue marks rows whose old score needed a disallowed profile.
"""
import argparse
import datetime
import json
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

GUEST_DIR = '/home/dw2/dw2-cache/rescore'
GUEST_SCRIPT = r'''
import json, subprocess, sys, os, concurrent.futures as cf
from pathlib import Path
repo = Path('/home/dw2/wt/rescore'); out = Path(sys.argv[2]); jobs = int(sys.argv[3])
rows = json.load(open(sys.argv[1]))
def one(r):
    best = None
    unit = repo / r['unit']
    src = next((p for p in (unit.with_suffix('').with_suffix('.c'), unit.with_suffix('').with_suffix('.cpp'))
                if p.exists()), None)
    if src is None:
        return dict(r, best=None, err='no source')
    meta = json.loads(unit.read_text())
    res = []
    for k, prof in enumerate(r['allowed']):
        work = Path(os.environ.get('TMPDIR', '/tmp')) / 'rescore' / r['symbol'][:60] / str(k)
        work.mkdir(parents=True, exist_ok=True)
        obj = work / 't.o'
        cc = subprocess.run(['python3', 'tools/cc.py', str(src), '-o', str(obj), *prof, '-I', str(src.parent)],
                            cwd=repo, capture_output=True, text=True)
        if cc.returncode:
            res.append((prof, None)); continue
        opts = ['--symbol', meta.get('symbol', r['symbol']), '--original-address', r['addr']] + meta.get('check', [])
        if meta.get('bindings'):
            opts += ['--bindings', str(repo / meta['bindings'])]
        d = subprocess.run(['python3', 'tools/diff.py', str(obj), *opts], cwd=repo, capture_output=True, text=True)
        line = next((l for l in d.stdout.splitlines() if l.startswith('score')), None)
        res.append((prof, int(line.split()[1]) if line else None))
    ok = [x for x in res if x[1] is not None]
    if ok:
        best = min(ok, key=lambda x: x[1])
    return dict(r, best=best[1] if best else None, best_profile=best[0] if best else None,
                tried=[(p, s) for p, s in res])
with cf.ThreadPoolExecutor(jobs) as ex:
    done = list(ex.map(one, rows))
out.write_text(json.dumps(done))
'''


def build_jobs():
    state = C.current_state()
    tu_prof = {}
    for s in state:
        if s['state'] in C.EXACT and s['side']:
            tu_prof.setdefault(C.tu_of(s['side']), {})[C.profile_of(s['sc'])] = s['sc']['compile']
    jobs = []
    for s in state:
        if s['state'] in C.EXACT or not s['side']:
            continue
        allowed = tu_prof.get(C.tu_of(s['side']), {})
        if not allowed or C.profile_of(s['sc']) in allowed:
            continue        # profile already allowed (or no sibling to compare): its score stands
        jobs.append(dict(addr=s['row']['address'], symbol=s['row']['symbol'], unit=s['side'],
                         old_score=s['sc'].get('score'), old_profile=s['sc']['compile'],
                         allowed=list(allowed.values())))
    return jobs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['start', 'collect'])
    ap.add_argument('--jobs', type=int, default=2)
    a = ap.parse_args()
    if a.cmd == 'start':
        jobs = build_jobs()
        print(f'{len(jobs)} rows use a profile no exact same-TU unit uses')
        vm.sync('rescore', 'main')
        vm.run(f'mkdir -p {GUEST_DIR}')
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / 'jobs.json').write_text(json.dumps(jobs))
            (Path(d) / 'rescore_guest.py').write_text(GUEST_SCRIPT)
            vm.put(Path(d) / 'jobs.json', f'{GUEST_DIR}/jobs.json')
            vm.put(Path(d) / 'rescore_guest.py', f'{GUEST_DIR}/rescore_guest.py')
        vm.run(f'cd {GUEST_DIR} && rm -f out.json done && (setsid nohup bash -c "nice -n 19 python3 '
               f'rescore_guest.py jobs.json out.json {a.jobs} > log 2>&1; touch done" < /dev/null > /dev/null 2>&1 &)')
        print('started in the guest; collect later with rescore.py collect')
        return 0
    r = vm.run(f'test -e {GUEST_DIR}/done && cat {GUEST_DIR}/out.json', check=False)
    if r.returncode:
        print('not finished yet')
        return 1
    rows = json.loads(r.stdout)
    out = C.ROOT / 'docs' / 'census' / f'rescore_{datetime.date.today():%m%d}.tsv'
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('addr\tsymbol\told_score\tallowed_score\tbest_profile\n')
        for x in sorted(rows, key=lambda x: (x['best'] is None, x['best'] or 0)):
            f.write(f"{x['addr']}\t{x['symbol']}\t{x['old_score']}\t{x['best']}\t"
                    f"{' '.join(x.get('best_profile') or [])}\n")
    print(f'wrote {out.relative_to(C.ROOT).as_posix()}: {len(rows)} rows')
    for x in rows:
        print(f"  {x['symbol']}: {x['old_score']} -> {x['best']} under allowed profiles")
    return 0


if __name__ == '__main__':
    sys.exit(main())
