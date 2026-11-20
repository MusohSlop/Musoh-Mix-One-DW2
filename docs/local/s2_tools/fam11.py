#!/usr/bin/env python3
import json, re, subprocess, sys
from pathlib import Path
REPO = Path('/home/dw2/wt/s2'); N = Path('/home/dw2/dw2-cache/s2/bld/pkg11')
OD = N / 'ee-gcc2.9-990721-olddor/lib/gcc-lib/ee/2.9-ee-990721/cc1'
ODD = N / 'ee-gcc2.9-990721-divnop-olddor/lib/gcc-lib/ee/2.9-ee-990721/cc1'
def opt(l, k, d=None):
    return l[l.index(k) + 1] if k in l else d
def score(u, extra):
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', u, *extra], capture_output=True, encoding='utf-8', errors='replace', cwd=REPO)
    m = re.search(r'^score (\d+)', r.stdout, re.M); return int(m.group(1)) if m else -1
out = open(sys.argv[1], 'w')
for uj in sorted(REPO.glob('src/**/*.unit.json')):
    j = json.loads(uj.read_text())
    if j.get('state') == 'exact': continue
    cv = opt(j['compile'], '--compiler-version', '2.9-ee-991111')
    if cv not in ('2.9-ee-990721', '2.9-ee-990721-divnop', '2.9-ee-990721-olddor', '2.9-ee-990721-divnop-olddor'): continue
    if opt(j['compile'], '--language', 'c') == 'c++': continue
    u = str(uj)[len(str(REPO)) + 1:-len('.unit.json')]
    a = score(u, [])
    b = score(u, ['--cc1', str(OD)]); c = score(u, ['--cc1', str(ODD)])
    out.write(f'{u}\t{cv}\t{a}\t{b}\t{c}\n'); out.flush()
print('done')
