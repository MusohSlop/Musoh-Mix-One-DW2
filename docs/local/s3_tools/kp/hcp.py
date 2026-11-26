#!/usr/bin/env python3
"""hce.py = hcd.py + semantic guard (sem.py: candidates that change the region's results score 10**6). hcd.py (hcb + profile env HC_CV, ly/id/fr..lc vars, no uv weight unless HC_UVW) BASE (hc4 + uv-block weight HC_UVW, keeps g_<global>_uv<n>.c) OUTDIR ITERS [seed]: annealed random device search for KMakeSp (pins, dead traps, deletes, swaps) in the
region between KPutsSetRGBAll and `if (mode)`. Keeps OUTDIR/best_<score>.c and a log. 3 evaluations per step."""
import sys, os, re, random, subprocess, math
from concurrent.futures import ThreadPoolExecutor
U = 'src/game_c/044_kanji/KMakeSp'
base, out, iters = sys.argv[1], sys.argv[2], int(sys.argv[3])
random.seed(int(sys.argv[4]) if len(sys.argv) > 4 else 1)
out = os.path.abspath(out); os.makedirs(out, exist_ok=True)
txt = open(base).read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1
b = txt.index('    if (mode)')
HEAD, REG, TAIL = txt[:a], txt[a:b].splitlines(keepends=True), txt[b:]
VARS = ['ly', 'left', 'top', 'right', 'bottom', 'q', 'id', 'first', 'last', 'u0', 'v0', 'u1', 'v1', 'fr', 'fc', 'lr', 'lc']
EXPR = ['w', 'kc.moji_h', 'kc.offset_y', 'kc.last_y', 'kc.x', 'kc.y', 'kc.cursor_x', 'kc.cursor_y', 'kc.offset_x', 'kc.last_x',
        'gResV_div', 'ly', 'top', 'left', 'q', 'right', 'bottom', 'ly * kc.moji_h']
def assigned(lines, i, v):
    s = ''.join(lines[:i])
    return re.search(r'(?<![\w.])%s\s*[+]?=(?!=)' % v, s) is not None
def mutate(lines):
    L = lines[:]
    k = random.random()
    if k < 0.35:
        i = random.randrange(len(L) + 1); v = random.choice(VARS)
        if not assigned(L, i, v): return None
        L.insert(i, '    __asm__("" : "+r"(%s)); /* FAKEMATCH */\n' % v)
    elif k < 0.6:
        i = random.randrange(len(L) + 1); e = random.choice(EXPR)
        for v in VARS:
            if re.search(r'\b%s\b' % v, e) and not e.startswith('kc') and not assigned(L, i, v): return None
        L.insert(i, '    { int dmy = 1 / (%s); } /* FAKEMATCH */\n' % e)
    elif k < 0.8:
        idx = [j for j, l in enumerate(L) if 'FAKEMATCH' in l and l.strip().startswith(('__asm__', '{ int dmy', '{ int t, dmy'))]
        if not idx: return None
        del L[random.choice(idx)]
    else:
        i = random.randrange(len(L) - 1)
        L[i], L[i + 1] = L[i + 1], L[i]
    return L

exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mut2.py')).read()); exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mut3.py')).read()); exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mut4.py')).read())
UVW = int(os.environ.get('HC_UVW', '0')); GB = [10**6]
import importlib.util as _iu
_sp = _iu.spec_from_file_location('sem', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'sem.py')); sem = _iu.module_from_spec(_sp); _sp.loader.exec_module(sem)
SEMREF = sem.region(open('/home/dw2/wt/s3/src/game_c/044_kanji/KMakeSp.c').read())
NBAD = [0]
def score(lines, tag):
    full = render(HEAD + ''.join(lines) + TAIL)
    if full is None: return 10**6
    if not sem.check(SEMREF, sem.region(full))[0]: NBAD[0] += 1; return 10**6
    f = '%s/c_%s.c' % (out, tag); open(f, 'w').write(full)
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s3/kp/t.py', U, '--src', f, '--cv', os.environ.get('HC_CV', '2.9-ee-990721-divnop-1104-edetach')], capture_output=True, text=True, cwd='/home/dw2/wt/s3', env=dict(os.environ, WT='/home/dw2/wt/s3'))
    sc = re.findall(r'score (\d+)', r.stdout); sz = re.findall(r'compiled size (\d+)', r.stdout)
    if not sc: os.remove(f); return 10**6
    s = int(sc[0]); g = s
    uv = 0
    for l in r.stdout.splitlines():
        if len(l) < 68 or l[60] == ' ': continue
        try: ad = int(l[:6], 16) if l[:6].strip() else int(l[62:67], 16)
        except ValueError: continue
        if 0x23c <= ad < 0x2d8: uv += 1
    s += UVW * uv
    if g < GB[0] and sz and sz[0] == '840':
        GB[0] = g; open('%s/g_%d_uv%d.c' % (out, g, uv), 'w').write(open(f).read()) if os.path.exists(f) else None
    if not sz or sz[0] != '840': s += 1000
    os.remove(f)
    if 'MATCH' in r.stdout and 'MISMATCH' not in r.stdout: s = 0
    return s
cur = REG; cs = score(cur, 'init'); best = cs
log = open(out + '/log.txt', 'a'); log.write('start %d\n' % cs); log.flush()
T = float(os.environ.get('HC_T', '6')); since = 0; bestl = cur
with ThreadPoolExecutor(3) as ex:
    for it in range(iters):
        cands = []
        while len(cands) < 3:
            m = mutate(cur)
            if m is not None and m != cur: cands.append(m)
        res = list(ex.map(lambda x: (score(x[1], '%d_%d' % (it, x[0])), x[1]), enumerate(cands)))
        s, m = min(res, key=lambda r: r[0])
        if s <= cs or random.random() < math.exp(-(s - cs) / T):
            cur, cs = m, s
        if s < best:
            best = s; bestl = m; open('%s/best_%d.c' % (out, s), 'w').write(render(HEAD + ''.join(m) + TAIL))
            log.write('it %d best %d\n' % (it, s)); log.flush()
            if s == 0: break
        if it % 20 == 0: log.write('it %d cur %d best %d\n' % (it, cs, best)); log.flush()
        T = max(float(os.environ.get('HC_TMIN', '1.5')), T * 0.998)
        since = 0 if s < best + 0 and s == best else since + 1
        if since > 300: cur, cs, since = bestl, best, 0; log.write('restart\n')




