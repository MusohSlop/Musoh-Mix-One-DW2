#!/usr/bin/env python3
"""ga.py DIR: global-alloc order of DIR/x.i.greg with hard reg, refs, live length, priority and the first set of each pseudo (from x.i.lreg)."""
import re, sys, math, subprocess
d = sys.argv[1]
g = open(d + '/x.i.greg', errors='replace').read()
order = [int(x) for x in re.search(r'regs to allocate:([ \d\n()]*)', g).group(1).replace('\n', ' ').split() if x.isdigit()]
info = {int(m.group(1)): (int(m.group(2)), int(m.group(3))) for m in re.finditer(r'Register (\d+), refs = (\d+), live_length = (\d+)', g)}
disp = {int(a): int(b) for a, b in re.findall(r'(\d+) in (\d+)', g[g.index('Register dispositions'):])}
r = subprocess.run([sys.executable, 'rtl.py', d + '/x.i.lreg', 'set_motion_effect'], capture_output=True, text=True).stdout.splitlines()
first = {}
for l in r:
    m = re.match(r'\s*(\d+) \w (r(\d+)) = (.*)', l)
    if m and int(m.group(3)) not in first: first[int(m.group(3))] = (m.group(1), m.group(4)[:50])
names = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
for p in order:
    n, l = info.get(p, (0, 1))
    pr = (math.floor(math.log2(n)) * n / l * 10000) if n else 0
    h = disp.get(p, -1)
    print(p, names[h] if 0 <= h < 32 else ('f%d' % (h - 32) if h >= 32 else 'none'), 'refs', n, 'len', l, 'pri', int(pr), first.get(p, ('', ''))[0], first.get(p, ('', ''))[1])
