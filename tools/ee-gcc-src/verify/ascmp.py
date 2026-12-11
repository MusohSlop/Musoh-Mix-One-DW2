#!/usr/bin/env python3
"""Assemble .s files with a reference assembler (qemu) and a candidate (native or qemu); compare objects.
usage: ascmp.py REF_AS CAND_AS OUTDIR [-G N] [--cand-qemu] S...
"""
import argparse, os, pathlib, subprocess, concurrent.futures as cf, collections
T = pathlib.Path(os.environ.get('DW2_EE_TOOLCHAIN', pathlib.Path(__file__).resolve().parents[2] / 'ee-gcc'))
RUN = [str(T/'qemu-i386'), str(T/'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(T/'runtime/usr/lib32')]
ap = argparse.ArgumentParser(); ap.add_argument('ref'); ap.add_argument('cand'); ap.add_argument('out')
ap.add_argument('-G', default='8'); ap.add_argument('--cand-qemu', action='store_true'); ap.add_argument('-j', type=int, default=2)
ap.add_argument('files', nargs='+'); a = ap.parse_args()
out = pathlib.Path(a.out); out.mkdir(parents=True, exist_ok=True)
def one(s):
    r = []
    for tag, asm, q in (('ref', a.ref, True), ('cand', a.cand, a.cand_qemu)):
        o = out/(pathlib.Path(s).name + '.' + tag + '.o')
        p = subprocess.run((RUN if q else []) + [asm, '-G', a.G, '-o', str(o), s], capture_output=True)
        r.append((p.returncode, o.read_bytes() if o.exists() and not p.returncode else p.stderr[-200:]))
    if r[0][0] or r[1][0]: return (s, 'rc %d %d' % (r[0][0], r[1][0]))
    return (s, 'same' if r[0][1] == r[1][1] else 'DIFF')
with cf.ThreadPoolExecutor(a.j) as ex: res = list(ex.map(one, a.files))
print(collections.Counter(x[1] for x in res))
for x in res:
    if x[1] != 'same': print(*x)
