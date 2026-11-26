#!/usr/bin/env python3
"""ev.py FILE...: score each KMakeSp draft (edetach profile unless EV_CV) in parallel and sem-check it vs plain.
Prints `score size sem file`, sorted by score."""
import sys, os, re, subprocess
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, '/home/dw2/dw2-cache/s2/kl'); import sem
U = 'src/game_c/044_kanji/KMakeSp'
CV = os.environ.get('EV_CV', '2.9-ee-990721-divnop-1104-edetach')
REF = open('/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c').read()
def one(f):
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', os.path.abspath(f), '--cv', CV], capture_output=True, text=True, cwd='/home/dw2/wt/s2')
    m = re.search(r'^score (\d+)', r.stdout, re.M); s = int(m.group(1)) if m else 99999
    m = re.search(r'compiled size (\d+)', r.stdout); sz = int(m.group(1)) if m else 0
    if os.environ.get('EV_NOSEM'): ok = '-'
    else:
        try: t = open(f).read(); ok, why = sem.check(sem.region(REF), sem.region(t), sem.decls(REF), sem.decls(t)); ok = 'OK' if ok else 'BAD'
        except Exception as e: ok = 'ERR'
    return s, sz, ok, f
with ThreadPoolExecutor(int(os.environ.get('EV_J', '12'))) as ex:
    res = list(ex.map(one, sys.argv[1:]))
for s, sz, ok, f in sorted(res): print(s, sz, ok, f)
