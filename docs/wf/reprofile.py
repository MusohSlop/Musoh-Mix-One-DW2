"""reprofile.py: main's standing re-profile sweep (Daniel, 11-19: run it each cycle).

  python -B docs/wf/reprofile.py [--rows rescore]   check every row whose recorded profile no exact same-TU
                                                    unit uses (or whose rescore came out worse) against its
                                                    TU's exact sidecar siblings

For each such row it compiles every exact sidecar sibling of the TU under the row's own profile and checks
MATCH. A row whose siblings all stay MATCH, with no `--flag=-fno-...` beyond `-fno-exceptions`, is
re-profilable under the 10:46Z rule: re-profile the siblings first (through the gate), then the row can use
its better score. Writes docs/census/reprofile_MMDD.tsv (addr, symbol, score_own, score_allowed, verdict,
blocking siblings, profile) and prints the re-profilable rows.
"""
import argparse
import csv
import datetime
import json
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

GUEST = r'''
import json, subprocess, sys
from pathlib import Path
repo = Path('/home/dw2/wt/rescore'); jobs = json.load(open(sys.argv[1])); out = []
for j in jobs:
    res = []
    for side, sym in j['sibs']:
        u = repo / side; meta = json.loads(u.read_text())
        src = next((p for p in (u.with_suffix('').with_suffix('.c'), u.with_suffix('').with_suffix('.cpp')) if p.exists()), None)
        o = Path('/tmp/reprofile.o')
        cc = subprocess.run(['python3', 'tools/cc.py', str(src), '-o', str(o), *j['profile'], '-I', str(src.parent)],
                            cwd=repo, capture_output=True, text=True)
        if cc.returncode:
            res.append((sym, 'COMPILE_FAIL')); continue
        opts = ['--symbol', meta.get('symbol', sym)] + meta.get('check', [])
        if meta.get('bindings'):
            opts += ['--bindings', str(repo / meta['bindings'])]
        c = subprocess.run(['python3', 'tools/check.py', '--original', 'inputs/extracted/SLPM_620.05', '--object',
                            str(o), *opts], cwd=repo, capture_output=True, text=True)
        res.append((sym, 'MATCH' if c.returncode == 0 else 'MISMATCH'))
    out.append(dict(j, res=res))
print(json.dumps(out))
'''
ALLOWED_FLAGS = {'--flag=-fno-exceptions'}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.parse_args()
    state = C.current_state()
    resc = {}
    fs = sorted((C.ROOT / 'docs' / 'census').glob('rescore_*.tsv'))
    if fs:
        for r in csv.DictReader(open(fs[-1], encoding='utf-8'), delimiter='\t'):
            resc[r['addr']] = r['allowed_score']
    tu_prof = {}
    for s in state:
        if s['state'] in C.EXACT and s['side']:
            tu_prof.setdefault(C.tu_of(s['side']), set()).add(C.profile_of(s['sc']))
    jobs = []
    for s in state:
        if s['state'] in C.EXACT or not s['side']:
            continue
        prof = C.profile_of(s['sc'])
        tu = C.tu_of(s['side'])
        if prof in tu_prof.get(tu, {prof}):
            continue
        if set(prof[4]) - ALLOWED_FLAGS:
            continue                 # needs a -fno crutch: decision 4 forbids it, no sweep
        sibs = [(x['side'], x['row']['symbol']) for x in state
                if x['state'] in C.EXACT and x['side'] and C.tu_of(x['side']) == tu]
        jobs.append(dict(addr=s['row']['address'], symbol=s['row']['symbol'], score=s['sc'].get('score'),
                         allowed=resc.get(s['row']['address']), profile=s['sc']['compile'], sibs=sibs))
    print(f'{len(jobs)} rows to check')
    if not jobs:
        return 0
    vm.sync('rescore', 'main')
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / 'j.json').write_text(json.dumps(jobs))
        (Path(d) / 'g.py').write_text(GUEST)
        vm.put(Path(d) / 'j.json', '/home/dw2/dw2-cache/rescore/reprofile.json')
        vm.put(Path(d) / 'g.py', '/home/dw2/dw2-cache/rescore/reprofile.py')
    r = vm.run('cd /home/dw2/wt/rescore && nice -n 10 python3 /home/dw2/dw2-cache/rescore/reprofile.py '
               '/home/dw2/dw2-cache/rescore/reprofile.json', timeout=3600)
    out = json.loads(r.stdout.strip().splitlines()[-1])
    path = C.ROOT / 'docs' / 'census' / f'reprofile_{datetime.date.today():%m%d}.tsv'
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('addr\tsymbol\tscore_own\tscore_allowed\tverdict\tblocking\tprofile\n')
        for j in sorted(out, key=lambda j: (j['score'] or 9999)):
            bad = [s for s, v in j['res'] if v != 'MATCH']
            verdict = 'reprofilable' if j['res'] and not bad else 'blocked'
            f.write(f"{j['addr']}\t{j['symbol']}\t{j['score']}\t{j['allowed']}\t{verdict}\t{','.join(bad[:5])}\t"
                    f"{' '.join(j['profile'])}\n")
            if verdict == 'reprofilable':
                print(f"reprofilable {j['symbol']} score {j['score']} (allowed {j['allowed']}), "
                      f"{len(j['res'])} siblings: {' '.join(j['profile'])}")
    print(f'wrote {path.relative_to(C.ROOT).as_posix()}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
