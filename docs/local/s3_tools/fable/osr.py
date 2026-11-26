#!/usr/bin/env python3
"""osr.py SRC DUMP.sched ORDER0 OUTDIR [steps] [seed]: search sched1 orders (oracle cc1, DW2_S1FORCE) for the
order whose final code is closest to the original.  Neighbour = move one insn inside its dependence window.
Score = (mismatching lines in 0x15c..0x254, total diff score).  Diagnostic only."""
import sys, os, re, random, subprocess, json
from concurrent.futures import ThreadPoolExecutor
F = '/home/dw2/dw2-cache/fable'
CC1 = F + '/bo/gcc/cc1'
U = 'src/game_c/044_kanji/KMakeSp'
src = os.path.abspath(sys.argv[1]); dump = sys.argv[2]; order0 = [int(x) for x in open(sys.argv[3]).read().split()]
out = os.path.abspath(sys.argv[4]); steps = int(sys.argv[5]) if len(sys.argv) > 5 else 200; seed = int(sys.argv[6]) if len(sys.argv) > 6 else 1
LO = int(os.environ.get('OS_LO', '15c'), 16); HI = int(os.environ.get('OS_HI', '254'), 16)
J = int(os.environ.get('OS_J', '10')); T = float(os.environ.get('OS_T', '0'))
os.makedirs(out, exist_ok=True)
random.seed(seed)

def deps(dump, blk='5'):
    succ = {}; inb = False
    for l in open(dump, errors='replace'):
        if re.match(r';;   -- basic block %s from' % blk, l): inb = True; continue
        if not inb: continue
        if 'Ready list initially' in l: break
        m = re.match(r';;\s+(\d+)\s+(-?\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+\d+ -\s+\d+\s+(\w+)\s*:\s*(.*)', l)
        if m: succ[int(m.group(1))] = [int(x) for x in m.group(8).split()]
    return succ
SUCC = deps(dump)
S = set(order0)
succ = {u: [v for v in SUCC.get(u, []) if v in S] for u in order0}
pred = {u: [] for u in order0}
for u in order0:
    for v in succ[u]: pred[v].append(u)

def valid(o):
    pos = {u: i for i, u in enumerate(o)}
    return all(pos[u] < pos[v] for u in o for v in succ[u])

def ev(o, tag):
    f = '%s/o_%s.txt' % (out, tag)
    open(f, 'w').write(' '.join(map(str, o)) + '\n')
    env = dict(os.environ, DW2_S1FORCE=f, WT='/home/dw2/wt/s3')
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', src, '--cc1', CC1], capture_output=True, text=True, cwd='/home/dw2/wt/s3', env=env)
    m = re.search(r'^score (\d+)', r.stdout, re.M)
    if not m or 'DW2FORCE' in r.stderr or 'DW2FORCE' in r.stdout: return (9999, 99999)
    sc = int(m.group(1))
    m2 = re.search(r'compiled size (\d+)', r.stdout)
    if not m2 or int(m2.group(1)) != 840: return (5000, sc)
    cur = 0; n = 0
    for l in r.stdout.split('\n'):
        m = re.match(r'\s{1,5}([0-9a-f]{1,4}) [0-9a-f]{8} ', l)
        if m: cur = int(m.group(1), 16)
        if len(l) > 60 and l[60] != ' ' and not l.startswith('-') and LO <= cur <= HI and re.match(r'\s', l): n += 1
    return (n, sc)

def neighbour(o):
    o = list(o)
    for _ in range(50):
        i = random.randrange(len(o)); u = o[i]
        rest = o[:i] + o[i + 1:]
        pos = {x: k for k, x in enumerate(rest)}
        lo = max([pos[p] for p in pred[u]] + [-1]) + 1
        hi = min([pos[s] for s in succ[u]] + [len(rest)])
        if hi <= lo: continue
        if random.random() < 0.5:
            c = [j for j in range(max(lo, i - 3), min(hi, i + 3) + 1) if j != i]
        else:
            c = [j for j in range(lo, hi + 1) if j != i]
        if not c: continue
        j = random.choice(c)
        return rest[:j] + [u] + rest[j:]
    return o

assert valid(order0), 'order0 invalid'
cur = order0; cs = ev(cur, 'cur'); best = cur; bs = cs
print('start', cs, flush=True)
seen = {tuple(cur)}
for step in range(steps):
    cand = []
    for k in range(J * 3):
        n = neighbour(cur)
        if tuple(n) in seen: continue
        seen.add(tuple(n)); cand.append(n)
        if len(cand) == J: break
    if not cand: continue
    with ThreadPoolExecutor(J) as ex:
        res = list(ex.map(lambda a: ev(a[1], 'c%d' % a[0]), enumerate(cand)))
    k = min(range(len(cand)), key=lambda i: res[i])
    if res[k] < cs or (T > 0 and random.random() < 2.718281828 ** (-(res[k][0] - cs[0] + (res[k][1] - cs[1]) / 20.0) / T)):
        cur = cand[k]; cs = res[k]
        if cs < bs:
            best = cur; bs = cs
            open(out + '/best.txt', 'w').write(' '.join(map(str, best)) + '\n')
            print(step, 'best', bs, flush=True)
    if bs[0] == 0 and bs[1] == 0: break
    if step % 20 == 0: print(step, 'cur', cs, 'best', bs, flush=True)
print('final', bs, ' '.join(map(str, best)))
