#!/usr/bin/env python3
"""mo.py SRC NAME=ORDER...: run oracle compiles in parallel (ORDER = space separated uids in quotes), print scores."""
import sys, subprocess, os
from concurrent.futures import ThreadPoolExecutor
F = '/home/dw2/dw2-cache/fable'
src = os.path.abspath(sys.argv[1])
jobs = []
for a in sys.argv[2:]:
    n, o = a.split('=', 1)
    open('%s/o_%s.txt' % (F, n), 'w').write(o + '\n')
    jobs.append(n)
def one(n):
    r = subprocess.run(['sh', F + '/oc.sh', src, '%s/R_%s' % (F, n), '%s/o_%s.txt' % (F, n)], capture_output=True, text=True)
    return n, ' | '.join(l[:150] for l in r.stdout.strip().split('\n')[-2:])
with ThreadPoolExecutor(10) as ex:
    for n, s in ex.map(one, jobs): print(n, s)
