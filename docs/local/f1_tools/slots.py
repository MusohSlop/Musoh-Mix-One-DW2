#!/usr/bin/env python3
"""slots.py GREG LREG: for the last function, list each sp slot >= LO with the pseudo that lives there
(found by matching insn uids: lreg has the pseudo, greg has the stack mem) and the pseudo's lreg summary line."""
import re, sys, collections
g = open(sys.argv[1]).read(); l = open(sys.argv[2]).read()
def insns(t):
    out = {}
    for m in re.finditer(r'^\((?:insn|jump_insn|call_insn)(?:/\w)* (\d+) \d+ \d+ ', t, re.M):
        j = t.find('\n\n', m.end()); out[int(m.group(1))] = t[m.start():j]
    return out
gi, li = insns(g), insns(l)
slot = collections.defaultdict(collections.Counter)
for uid, gt in gi.items():
    offs = set(int(x) for x in re.findall(r'\(mem(?:/\w)*:[SD]I \(plus:SI \(reg:SI 29 sp\)\s*\(const_int (\d+)\)\)', gt))
    if uid not in li: continue
    pse = [int(x) for x in re.findall(r'\(reg(?:/\w)*:[SD]I (\d+)\)', li[uid]) if int(x) >= 76]
    gps = set(int(x) for x in re.findall(r'\(reg(?:/\w)*:[SD]I (\d+)', gt))
    for o in offs:
        for p in set(pse): slot[o][p] += 1
info = {int(m.group(1)): m.group(0) for m in re.finditer(r'^Register (\d+) used.*$', l, re.M)}
disp = {}
m = re.search(r';; Register dispositions:\n((?:.*\n)+?)\n', g)
for a, b in re.findall(r'(\d+) in (\d+)', m.group(1) if m else ''): disp[int(a)] = int(b)
for o in sorted(slot):
    if o < 280: continue
    cands = [(c, p) for p, c in slot[o].items() if p not in disp]
    cands.sort(reverse=True)
    print(o, [(p, c) for c, p in cands[:2]], info.get(cands[0][1], '')[:110] if cands else '')
