#!/usr/bin/env python3
"""greedy2.py = greedy.py + sem.py guard, 9 workers. greedy.py BASE.c OUTDIR CV [rounds]: best-improvement search over the KMakeSp region (between KPutsSetRGBAll and
`if (mode)`): insert a glued `__asm__("" : "+r"(v))` for each var at each line, delete an asm, swap two adjacent lines.
Each round scores the whole neighbourhood (12 workers) and keeps the best if it is lower; 840 B required."""
import sys, os, re, json, subprocess
from concurrent.futures import ThreadPoolExecutor
U = 'src/game_c/044_kanji/KMakeSp'
base, out, CV = sys.argv[1], sys.argv[2], sys.argv[3]; R = int(sys.argv[4]) if len(sys.argv) > 4 else 30
out = os.path.abspath(out); os.makedirs(out, exist_ok=True)
txt = open(base).read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1; b = txt.index('    if (mode)')
HEAD, TAIL = txt[:a], txt[b:]
cur = txt[a:b].split('\n')
VARS = ['ly', 'q', 'top', 'left', 'right', 'bottom', 'id', 'first', 'last', 'u0', 'v0', 'u1', 'v1', 'fr', 'fc', 'lr', 'lc']
ASM = '    __asm__("" : "+r"(%s)); /* FAKEMATCH */'
def ok_after(L, i, v):
    s = '\n'.join(L[:i + 1])
    if not re.search(r'(?<![\w.])%s\s*=(?!=)' % v, s): return False
    # var must be in scope: inner-block vars only inside the inner block
    if v in ('fr', 'fc', 'lr', 'lc'):
        o = s.rfind('int size'); return o >= 0 and s.count('}', o) == 0
    return True
import importlib.util as _iu
_sp = _iu.spec_from_file_location('sem', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'sem.py')); sem = _iu.module_from_spec(_sp); _sp.loader.exec_module(sem)
SEMREF = sem.region(open('/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c').read())
def score(item):
    name, L = item
    if not sem.check(SEMREF, chr(10).join(L))[0]: return 10**6
    f = '%s/c_%s.c' % (out, name); open(f, 'w').write(HEAD + '\n'.join(L) + TAIL)
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', f, '--cv', CV], capture_output=True, text=True, cwd='/home/dw2/wt/s2')
    os.remove(f)
    sc = re.findall(r'score (\d+)', r.stdout); sz = re.findall(r'compiled size (\d+)', r.stdout)
    if 'MATCH' in r.stdout and 'MISMATCH' not in r.stdout: return 0
    if not sc or not sz or sz[0] != '840': return 10**6
    return int(sc[0])
cs = score(('init', cur)); log = open(out + '/log.txt', 'a'); log.write('start %d\n' % cs); log.flush()
for rd in range(R):
    cand = {}
    for i in range(len(cur)):
        s = cur[i].strip()
        if 'FAKEMATCH' in cur[i] and s.startswith('__asm__'):
            cand['d%d' % i] = cur[:i] + cur[i + 1:]
        if i + 1 < len(cur) and cur[i].strip() and cur[i + 1].strip() and not cur[i].strip().startswith('{') and cur[i].strip() != '}' and cur[i + 1].strip() != '}' and not cur[i + 1].strip().startswith('{'):
            cand['s%d' % i] = cur[:i] + [cur[i + 1], cur[i]] + cur[i + 2:]
        if not s or s.startswith('{') and not s.endswith(';'): continue
        for v in VARS:
            if ok_after(cur, i, v): cand['a%d_%s' % (i, v)] = cur[:i + 1] + [ASM % v] + cur[i + 1:]
    with ThreadPoolExecutor(9) as ex: res = list(ex.map(lambda kv: (score(kv), kv[0]), cand.items()))
    res.sort(); s, k = res[0]
    log.write('round %d: %d cands, best %d (%s), cur %d\n' % (rd, len(cand), s, k, cs)); log.flush()
    if s >= cs: break
    cur, cs = cand[k], s
    open('%s/best_%d.c' % (out, s), 'w').write(HEAD + '\n'.join(cur) + TAIL)
    if s == 0: break
log.write('end %d\n' % cs)
