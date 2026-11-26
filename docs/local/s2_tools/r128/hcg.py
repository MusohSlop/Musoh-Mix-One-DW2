#!/usr/bin/env python3
"""hcg.py BASE OUTDIR ITERS [seed]: hcf.py (kl/hce.py with hard-register pin lines frozen) plus a mutation that inserts an
input-only zero-byte asm `__asm__("" : : "r"(v));` (life/ref lever for local-alloc qtys; it is not deleted as dead)."""
import sys, os
H = '/home/dw2/dw2-cache/s2/kl/hce.py'
src = open(H).read()
src = src.replace("UVW = int(", '''_m0 = mutate
def mutate(lines):
    if random.random() < 0.3:
        L = lines[:]; i = random.randrange(len(L) + 1); v = random.choice(VARS)
        if not assigned(L, i, v): return None
        L.insert(i, '    __asm__("" : : "r"(%s)); /* FAKEMATCH */NL'.replace("NL", chr(10)) % v)
        return L
    m = _m0(lines)
    if m is None: return None
    P = lambda L: sorted(l for l in L if 'asm("$' in l)
    return m if P(m) == P(lines) else None
UVW = int(''', 1)
g = {'__file__': H, '__name__': '__main__'}
exec(compile(src, H, 'exec'), g)
