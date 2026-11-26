#!/usr/bin/env python3
"""hch.py BASE OUTDIR ITERS [seed]: kl/hce.py plus (a) input-only zero-byte asm inserts `__asm__("" : : "r"(v));` and
(b) re-registering one existing hard-register pin asm("$N") to another N; pin lines are not deleted (other moves allowed)."""
import sys, os
H = '/home/dw2/dw2-cache/s2/kl/hce.py'
src = open(H).read()
src = src.replace("UVW = int(", '''_m0 = mutate
REGS = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 24, 25]
def mutate(lines):
    k = random.random()
    if k < 0.25:
        L = lines[:]; i = random.randrange(len(L) + 1); v = random.choice(VARS)
        if not assigned(L, i, v): return None
        L.insert(i, '    __asm__("" : : "r"(%s)); /* FAKEMATCH */NL'.replace("NL", chr(10)) % v)
        return L
    if k < 0.4:
        idx = [j for j, l in enumerate(lines) if 'asm("$' in l]
        if not idx: return None
        L = lines[:]; j = random.choice(idx); ms = list(re.finditer(r'asm\("\$(\d+)"\)', L[j]))
        m = random.choice(ms); n = random.choice(REGS)
        L[j] = L[j][:m.start(1)] + str(n) + L[j][m.end(1):]
        return L
    m = _m0(lines)
    if m is None: return None
    C = lambda L: sum(l.count('asm("$') for l in L)
    return m if C(m) == C(lines) else None
UVW = int(''', 1)
g = {'__file__': H, '__name__': '__main__'}
exec(compile(src, H, 'exec'), g)
