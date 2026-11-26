#!/usr/bin/env python3
"""md.py SRC NAME=SPEC...: oracle compiles in parallel.  SPEC = ';'-separated items: 'd A B k' (dep), 'p UID delta' (prio)."""
import sys, subprocess, os, re
from concurrent.futures import ThreadPoolExecutor
F = '/home/dw2/dw2-cache/fable'
src = os.path.abspath(sys.argv[1])
jobs = []
for a in sys.argv[2:]:
    n, spec = a.split('=', 1)
    d = [x.split()[1:] for x in spec.split(';') if x.strip().startswith('d')]
    p = [x.split()[1:] for x in spec.split(';') if x.strip().startswith('p')]
    open('%s/d_%s.txt' % (F, n), 'w').write(''.join(' '.join(x) + '\n' for x in d))
    open('%s/p_%s.txt' % (F, n), 'w').write(''.join(' '.join(x) + '\n' for x in p))
    jobs.append(n)
def one(n):
    env = dict(os.environ, DW2_S1DEPS='%s/d_%s.txt' % (F, n), DW2_S1PRIO='%s/p_%s.txt' % (F, n))
    r = subprocess.run(['sh', F + '/oc.sh', src, '%s/R_%s' % (F, n)], capture_output=True, text=True, env=env)
    t = open('%s/R_%s.diff' % (F, n), errors='replace').read()
    cur = 0; k = 0
    for l in t.split('\n'):
        m = re.match(r'\s{1,5}([0-9a-f]{1,4}) [0-9a-f]{8} ', l)
        if m: cur = int(m.group(1), 16)
        if len(l) > 60 and l[60] != ' ' and not l.startswith('-') and 0x15c <= cur <= 0x254 and re.match(r'\s', l): k += 1
    m = re.search(r'^score (\d+)', t, re.M); m2 = re.search(r'compiled size (\d+)', t)
    return n, 'main %d score %s size %s' % (k, m and m.group(1), m2 and m2.group(1))
with ThreadPoolExecutor(10) as ex:
    for n, s in ex.map(one, jobs): print(n, s)
