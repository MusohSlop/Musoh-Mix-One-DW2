#!/usr/bin/env python3
"""ra.py GREG [regnos...]: local / global / retry / final hard reg per pseudo from a diag-cc1 .greg dump."""
import sys, re
t = open(sys.argv[1]).read()
N = {i: n for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split())}
N.update({64: 'HI', 65: 'LO', 66: 'ACC', 76: 'X'})
def disp(sec):
    return {int(a): int(b) for a, b in re.findall(r'(\d+) in (\d+)', sec)}
loc = disp(t.split(';; DIAG local-alloc:')[1].split('\n')[1])
glo = disp(t.split(';; DIAG global-alloc:')[1].split('\n')[1])
fin = disp(t.split(';; Register dispositions:')[1].split(';; Hard regs')[0])
ret = {}
for a, b in re.findall(r';; DIAG retry (\d+) -> (-?\d+)', t): ret.setdefault(int(a), []).append(int(b))
regs = [int(x) for x in sys.argv[2:]] or sorted(set(glo) | set(fin))
n = lambda r: N.get(r, str(r)) if r is not None else '-'
for r in regs:
    print('%4d local %-4s global %-4s retry %-12s final %-4s' % (r, n(loc.get(r)), n(glo.get(r)) if r not in loc else '', ','.join(n(x) for x in ret.get(r, [])), n(fin.get(r))))
