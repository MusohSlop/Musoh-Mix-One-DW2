#!/usr/bin/env python3
"""vr.py SPEC.py: SPEC defines BASE (path) and V = {name: [(old, new), ...]}.  Compiles every variant (sidecar profile
unless CV is set in SPEC) and prints 'score main size name' sorted.  Variants are kept in OUT/<name>.c."""
import sys, os, re, subprocess
from concurrent.futures import ThreadPoolExecutor
F = '/home/dw2/dw2-cache/fable'
ns = {}; exec(open(sys.argv[1]).read(), ns)
base = open(ns['BASE']).read(); V = ns['V']; out = ns.get('OUT', F + '/vr_' + os.path.basename(sys.argv[1])[:-3])
cv = ns.get('CV'); cc1 = ns.get('CC1', F + '/bo/gcc/cc1')
os.makedirs(out, exist_ok=True)
U = 'src/game_c/044_kanji/KMakeSp'
def one(n):
    s = base
    for a, b in V[n]:
        if a not in s: return (99999, 999, 0, n + ' (no match: %r)' % a[:30])
        s = s.replace(a, b)
    f = '%s/%s.c' % (out, n); open(f, 'w').write(s)
    cmd = ['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', f]
    if cc1: cmd += ['--cc1', cc1]
    if cv: cmd += ['--cv', cv]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd='/home/dw2/wt/s3', env=dict(os.environ, WT='/home/dw2/wt/s3'))
    open('%s/%s.diff' % (out, n), 'w').write(r.stdout + r.stderr)
    if 'check.py: MATCH' in r.stdout or re.search(r'^MATCH', r.stdout, re.M): return (0, 0, 840, n + ' MATCH')
    m = re.search(r'^score (\d+)', r.stdout, re.M); m2 = re.search(r'compiled size (\d+)', r.stdout)
    if not m: return (99998, 999, 0, n + ' (compile error) ' + (r.stdout + r.stderr)[-200:].replace('\n', ' '))
    cur = 0; k = 0
    for l in r.stdout.split('\n'):
        mm = re.match(r'\s{1,5}([0-9a-f]{1,4}) [0-9a-f]{8} ', l)
        if mm: cur = int(mm.group(1), 16)
        if len(l) > 60 and l[60] != ' ' and not l.startswith('-') and 0x15c <= cur <= 0x254 and re.match(r'\s', l): k += 1
    return (int(m.group(1)), k, int(m2.group(1)) if m2 else 0, n)
with ThreadPoolExecutor(int(os.environ.get('VR_J', '10'))) as ex:
    res = list(ex.map(one, list(V)))
for r in sorted(res): print(*r)
