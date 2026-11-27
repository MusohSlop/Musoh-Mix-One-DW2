#!/usr/bin/env python3
"""preexp.py GCSEDUMP [regs...]: list PRE reaching regs in creation order with expression index, bucket (hash value) and text."""
import re, sys
t = open(sys.argv[1], errors='replace').read()
i = t.index('Expression hash table')
tab = t[i:t.index('\nPRE:', i)] if '\nPRE:' in t[i:] else t[i:]
ex = {}
for m in re.finditer(r'^Index (\d+) \(hash value (\d+)\)\n((?:  .*\n)+)', tab, re.M):
    ex[int(m.group(1))] = (int(m.group(2)), ' '.join(m.group(3).split()))
seen = {}
for m in re.finditer(r'PRE: redundant insn (\d+) \(expression (\d+)\) in bb (\d+), reaching reg is (\d+)', t):
    r = int(m.group(4))
    if r not in seen: seen[r] = int(m.group(2))
want = set(int(x) for x in sys.argv[2:])
for r, e in sorted(seen.items()):
    if want and r not in want: continue
    h, s = ex[e]
    s = re.sub(r'\(reg(/\w)*:\w+ (\d+)\)', r'r\2', s); s = re.sub(r'\(symbol_ref(/\w)*:\w+ \("([^"]*)"\)\)', r'`\2', s); s = re.sub(r'\(const_int (-?\d+)\)', r'\1', s)
    print(r, 'expr', e, 'bucket', h, s[:110])
print(len(seen), 'reaching regs; table', re.search(r'Expression hash table \((\d+) buckets, (\d+) entries', t).groups())
