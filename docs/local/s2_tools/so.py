"""so.py DUMP [blockno] [from] [to]: sched1 issue order of a block: t, uid, prio, deps, units, short rtl."""
import sys, re
L = open(sys.argv[1]).read().split('\n')
B = sys.argv[2] if len(sys.argv) > 2 else '5'
lo = int(sys.argv[3]) if len(sys.argv) > 3 else 0
hi = int(sys.argv[4]) if len(sys.argv) > 4 else 999
inb = False; prio = {}; order = []; t = None; txt = {}; ready = {}
for l in L:
    if re.match(r';;   -- basic block %s from' % B, l):
        inb = True; continue
    if not inb: continue
    if re.match(r';;   -- basic block \d+ from', l) or 'new basic block head' in l:
        break
    m = re.match(r';;\s+(\d+)\s+(-?\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+\d+ -\s+\d+\s+(\w+)', l)
    if m:
        prio[int(m.group(1))] = (int(m.group(5)), int(m.group(4)), m.group(7)); continue
    m = re.match(r';;\tReady list \(t =\s*(\d+)\):\s*(.*)', l)
    if m:
        t = int(m.group(1)); ready[t] = m.group(2).split(); continue
    m = re.search(r'scheduling insn <<<(\d+)>>>', l)
    if m: order.append((t, int(m.group(1))))
# texts from the visualization
for l in L:
    for m in re.finditer(r'\b(\d+)  (\S[^\s].{0,26}?)\s{2,}', l[10:] if l.startswith(';;   ') else ''):
        u = int(m.group(1))
        if u in prio and u not in txt: txt[u] = m.group(2)
for i, (t, u) in enumerate(order):
    if i < lo or i > hi: continue
    p = prio.get(u, ('?', '?', '?'))
    r = ' '.join('%s:%s' % (x, prio.get(int(x), ('?',))[0]) for x in ready.get(t, [])[:10])
    print('%3d t%-3s %4d p%-4s d%-2s %-6s %-28s | %s' % (i, t, u, p[0], p[1], p[2], txt.get(u, ''), r))
