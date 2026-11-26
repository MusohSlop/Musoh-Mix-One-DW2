#!/usr/bin/env python3
"""hcf.py BASE OUTDIR ITERS [seed]: kl/hce.py with every hard-register pin line (asm("$N")) frozen: a mutation that
adds, drops or edits such a line is rejected (moves by swap are allowed)."""
import sys, os
H = '/home/dw2/dw2-cache/s2/kl/hce.py'
src = open(H).read()
src = src.replace("UVW = int(", "_m0 = mutate\ndef mutate(lines):\n    m = _m0(lines)\n    if m is None: return None\n    P = lambda L: sorted(l for l in L if 'asm(\"$' in l)\n    return m if P(m) == P(lines) else None\nUVW = int(", 1)
g = {'__file__': H, '__name__': '__main__'}
exec(compile(src, H, 'exec'), g)
