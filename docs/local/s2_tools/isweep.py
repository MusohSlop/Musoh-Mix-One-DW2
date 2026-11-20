#!/usr/bin/env python3
"""isweep.py OUT.tsv [FLAG]: score every nonmatching 990721-family unit with and without FLAG (one compile at a time)."""
import json, re, subprocess, sys
from pathlib import Path
REPO = Path('/home/dw2/wt/s2')
out = Path(sys.argv[1]); flag = sys.argv[2] if len(sys.argv) > 2 else '-fno-sched-interblock'
FAM = ('2.9-ee-990721',)
def opt(l, k, d=None):
    return l[l.index(k) + 1] if k in l else d
def score(u, extra):
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', u, *extra], capture_output=True, text=True, cwd=REPO,
                       encoding='utf-8', errors='replace')
    m = re.search(r'^score (\d+)', r.stdout, re.M)
    return int(m.group(1)) if m else -1
done = set()
if out.exists():
    done = {l.split('\t')[0] for l in out.open()}
with out.open('a') as fo:
    for uj in sorted(REPO.glob('src/**/*.unit.json')):
        meta = json.loads(uj.read_text())
        if meta.get('state') in ('exact',):
            continue
        cv = opt(meta['compile'], '--compiler-version', '2.9-ee-991111')
        if not cv.startswith(FAM):
            continue
        u = str(uj)[len(str(REPO)) + 1:-len('.unit.json')]
        if u in done:
            continue
        a = score(u, []); b = score(u, ['--flag=' + flag])
        fo.write(f'{u}\t{cv}\t{a}\t{b}\t{b - a}\n'); fo.flush()
print('done')
