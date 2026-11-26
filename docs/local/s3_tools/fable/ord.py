import sys, re
"""ord.py DUMP.sched [FIRSTUID]: print block-5 sched1 issue order (uids) from FIRSTUID on, stopping before the first uid > 530."""
L = open(sys.argv[1], errors='replace').read().split('\n'); first = int(sys.argv[2]) if len(sys.argv) > 2 else 303
inb = False; o = []
for l in L:
    if re.match(r';;   -- basic block 5 from', l): inb = True; continue
    if inb and 'new basic block head' in l: break
    if inb:
        m = re.search(r'scheduling insn <<<(\d+)>>>', l)
        if m: o.append(int(m.group(1)))
i = o.index(first); o = o[i:]
out = []
for u in o:
    if u > 529: break
    out.append(u)
print(' '.join(map(str, out)))
