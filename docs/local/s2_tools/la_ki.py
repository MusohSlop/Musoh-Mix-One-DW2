#!/usr/bin/env python3
"""la.py SRC [TAG]: compile SRC with the local-alloc-instrumented cc1 (s2/bld/la) and print block-5 qtys of the
named kc loads: pseudo, qty, birth/death (half-insn index), priority, allocation order, result, free regs in fake/real window."""
import sys, os, re, subprocess
S = '/home/dw2/dw2-cache/s2'; WT = '/home/dw2/wt/s2'
src = sys.argv[1]; tag = sys.argv[2] if len(sys.argv) > 2 else 'x'
D = S + '/ki/la_' + tag; os.makedirs(D, exist_ok=True)
U = WT + '/src/game_c/044_kanji'
subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', WT + '/include', '-I', U, src, '-o', D + '/x.i'], check=True)
env = dict(os.environ, DW2_LA='1')
r = subprocess.run([WT + '/tools/ee-gcc/qemu-i386', S + '/bld/la/gcc/cc1', '-quiet', '-O2', '-G', '8', '-dl', 'x.i', '-o', 'x.s'],
                   cwd=D, env=env, capture_output=True, text=True)
la = r.stderr
N = "0 at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split()
lreg = open(D + '/x.i.lreg').read()
OFF = {'kx': 11820, 'ky': 11824, 'cx': 11756, 'ox': 11780, 'oy': 11784, 'cy': 11760, 'lx': 11808, 'mw': 11800, 'mh': 11804, 'ly': 11812}
names = {}
for nm, off in OFF.items():
    m = re.findall(r'\(set \(reg[/\w]*:SI (\d+)\)\s+\(mem[/\w]*:SI \(plus:SI \(reg[/\w]*:SI \d+\)\s+\(const_int %d' % off, lreg)
    for i, p in enumerate(m): names.setdefault(int(p), nm + ('' if i == 0 else str(i + 1)))
for g, nm in (('gScreenX', 'X'), ('gScreenY', 'Y'), ('gResV_div', 'R')):
    m = re.findall(r'\(set \(reg[/\w]*:SI (\d+)\)\s+\(mem[/\w]*:SI \(symbol_ref:SI \("%s"\)' % g, lreg)
    for i, p in enumerate(m): names.setdefault(int(p), nm + str(i + 1))
for m in re.finditer(r'\(set \(reg[/\w]*:SI (\d+)\)\s+\(mult:SI \(reg[/\w]*:SI (\d+)\)\s+\(reg[/\w]*:SI (\d+)\)', lreg):
    a, b = int(m.group(2)), int(m.group(3))
    if {names.get(a), names.get(b)} == {'lx', 'mw'}: names.setdefault(int(m.group(1)), 'P_lxmw')
blk = la[la.index('LA block 5 '):]; blk = blk[:blk.index('LA block 6 ')]
qty = {}
for m in re.finditer(r'LA ord (\d+) q(\d+) r([\d+r]+) b(\d+) d(\d+) refs(\d+) pri(\d+) calls\d+ cls\d+ alt\d+ fake(\w+) real(\w+)', blk):
    regs = [int(x) for x in m.group(3).split('+r')]
    qty[int(m.group(2))] = dict(o=int(m.group(1)), regs=regs, b=int(m.group(4)), d=int(m.group(5)), refs=int(m.group(6)),
                                pri=int(m.group(7)), fake=int(m.group(8), 16), real=int(m.group(9), 16))
res = {int(a): int(b) for a, b in re.findall(r'LA res q(\d+) r\d+ -> (-?\d+)', blk)}
def free(mask): return ','.join(N[i] for i in range(2, 16) if not mask >> i & 1)
rows = []
for q, d in qty.items():
    nm = [names[x] for x in d['regs'] if x in names]
    if nm: rows.append((d['b'], q, '/'.join(nm), d))
print('name         q  ord  birth death  pri  -> reg   free(fake)                  free(real)')
for b, q, nm, d in sorted(rows):
    print('%-12s %2d %4d  %4d %4d %5d  -> %-4s  %-27s %s' % (nm, q, d['o'], d['b'], d['d'], d['pri'], N[res[q]] if 0 <= res.get(q, -1) < 32 else res.get(q),
          free(d['fake']), free(d['real'])))
# who sits next to kx
kq = [q for b, q, nm, d in rows if nm.startswith('kx')]
if kq:
    k = qty[kq[0]]
    near = [(q2, d2) for q2, d2 in qty.items() if abs(d2['b'] - k['d']) <= 3 or abs(d2['d'] - k['b']) <= 3]
    print('kx neighbours:', ' '.join('q%d(r%d b%d d%d %s)' % (q2, d2['regs'][0], d2['b'], d2['d'], N[res[q2]] if 0 <= res.get(q2, -1) < 32 else '-') for q2, d2 in near))
