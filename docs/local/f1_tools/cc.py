#!/usr/bin/env python3
"""cc.py SRC OUTDIR [--cv V] [--lang c|c++] [--D X]... [--flag F]...: preprocess + cc1 with dumps kept in OUTDIR (guest, diagnostic)."""
import argparse, subprocess, sys
from pathlib import Path
REPO = Path('/home/dw2/wt/f1'); TC = REPO / 'tools/ee-gcc'; VAR = REPO / 'tools/ee-gcc-variants'
LOADER = [str(TC / 'qemu-i386'), str(TC / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(TC / 'runtime/usr/lib32')]
ap = argparse.ArgumentParser(); ap.add_argument('src'); ap.add_argument('out'); ap.add_argument('--cv', default='2.9-ee-991111')
ap.add_argument('--lang', default='c'); ap.add_argument('--D', action='append', default=[]); ap.add_argument('--flag', action='append', default=[])
ap.add_argument('--G', default='8'); ap.add_argument('--cc1')
a = ap.parse_args()
out = Path(a.out).resolve(); out.mkdir(parents=True, exist_ok=True)
ii = out / ('x.ii' if a.lang == 'c++' else 'x.i')
subprocess.run(['cpp', '-P', '-undef', '-nostdinc', *['-D' + d for d in a.D], '-I', str(REPO / 'include'), '-I', str(Path(a.src).resolve().parent),
                '-x', 'c', a.src, '-o', str(ii)], check=True)
fe = 'cc1plus' if a.lang == 'c++' else 'cc1'
if a.cc1: cmd = [str(TC / 'qemu-i386'), a.cc1]
elif a.cv == '2.9-ee-991111': cmd = LOADER + [str(TC / 'lib/gcc-lib/ee/2.9-ee-991111' / fe)]
elif a.cv == '2.9-ee-990721': cmd = LOADER + [str(VAR / 'ee-gcc2.9-990721/lib/gcc-lib/ee/2.9-ee-990721' / fe)]
else:
    d = VAR / ('ee-gcc' + a.cv.replace('-ee', '')); v = '2.9-ee-991111-01' if '991111-01' in a.cv else ('2.9-ee-991111' if '991111' in a.cv else '2.9-ee-990721')
    cmd = [str(TC / 'qemu-i386'), str(d / 'lib/gcc-lib/ee' / v / fe)]
r = subprocess.run(cmd + ['-quiet', '-O2', '-G', a.G, *a.flag, str(ii), '-o', str(out / 'x.s')], capture_output=True, text=True)
print(r.stderr[-1500:], end='')
sys.exit(r.returncode)
