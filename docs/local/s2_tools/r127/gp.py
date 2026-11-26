#!/usr/bin/env python3
"""gp.py BASE OUT [cv]: greedy hard-register pins (register T v asm("$N")) on KMakeSp's named locals; prints each round's best."""
import sys, os, re, subprocess, itertools
from concurrent.futures import ThreadPoolExecutor
B = '/home/dw2/dw2-cache/s2/r127/'
base, out = sys.argv[1], sys.argv[2]; cv = sys.argv[3] if len(sys.argv) > 3 else '2.9-ee-990721-divnop-1104-edetach'
out = os.path.abspath(out); os.makedirs(out, exist_ok=True)
sys.path.insert(0, '/home/dw2/dw2-cache/s2/kl'); import sem
_T = open('/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c').read(); REF = sem.region(_T); DREF = sem.decls(_T)
DECL = [r'(    int )(left, top, right, bottom)(;)', r'(    unsigned int )(id)(;)', r'(    int )(first, last)(; int u0)', r'(; int )(u0, v0, u1, v1)(;)',
        r'(\{ int )(w, q, ly)(;)', r'(int size = GLYPH_SIZE; int )(fr, fc, lr, lc)(;)']
def pin(src, v, reg):
    for d in DECL:
        m = re.search(d, src)
        if not m: continue
        names = [x.strip() for x in m.group(2).split(',')]
        if v not in names: continue
        rest = [x for x in names if x != v]
        typ = 'unsigned int' if v == 'id' else 'int'
        pre = m.group(1)
        if rest: new = pre + ', '.join(rest) + m.group(3) + ' register %s %s asm("$%d");' % (typ, v, reg)
        else: new = '    ' + 'register %s %s asm("$%d")' % (typ, v, reg) + m.group(3)
        if m.group(3) == '; int u0': new = pre + ', '.join(rest) + '; register int %s asm("$%d")' % (v, reg) + m.group(3)
        return src[:m.start()] + new + src[m.end():]
    return None
def score(src, tag):
    f = '%s/c_%s.c' % (out, tag); open(f, 'w').write(src)
    ok = sem.check(REF, sem.region(src), DREF, sem.strip(sem.decls(src)))[0]
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', 'src/game_c/044_kanji/KMakeSp', '--src', f, '--cv', cv], capture_output=True, text=True, cwd='/home/dw2/wt/s2')
    sc = re.findall(r'score (\d+)', r.stdout); sz = re.findall(r'compiled size (\d+)', r.stdout)
    os.remove(f)
    if not sc or not ok: return 10**6
    return int(sc[0]) + (0 if sz and sz[0] == '840' else 1000)
VARS = os.environ.get('GP_VARS', 'ly left top right bottom q id first last fr fc lr lc u0 v0 u1 v1').split()
REGS = [int(x) for x in os.environ.get('GP_REGS', '2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25').split()]
cur = open(base).read(); cs = score(cur, 'base'); print('base', cs, flush=True)
done = set()
while True:
    cands = []
    for v in VARS:
        if v in done: continue
        for r in REGS:
            s = pin(cur, v, r)
            if s: cands.append((v, r, s))
    with ThreadPoolExecutor(int(os.environ.get('GP_J', '6'))) as ex:
        res = list(ex.map(lambda c: score(c[2], '%s_%d' % (c[0], c[1])), cands))
    best = min(range(len(cands)), key=lambda i: res[i]) if cands else None
    top5 = sorted(zip(res, [(c[0], c[1]) for c in cands]))[:6]
    print('round', top5, flush=True)
    if best is None or res[best] >= cs: break
    cs = res[best]; v, r, cur = cands[best]; done.add(v)
    open('%s/best_%d.c' % (out, cs), 'w').write(cur); print('take', v, r, cs, flush=True)
print('end', cs)
