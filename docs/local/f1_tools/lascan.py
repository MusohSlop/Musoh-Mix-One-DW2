#!/usr/bin/env python3
"""lascan.py DIR...: compile every unit under src DIRs (JP and US) to .s with its sidecar cc1 and list unsplit `la` insns."""
import json, os, subprocess, sys, re
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
REPO = Path('/home/dw2/wt/f1'); TC = REPO / 'tools/ee-gcc'; VAR = REPO / 'tools/ee-gcc-variants'
LOADER = [str(TC / 'qemu-i386'), str(TC / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(TC / 'runtime/usr/lib32')]
out = Path('/home/dw2/dw2-cache/f1/las'); out.mkdir(exist_ok=True)
def opt(l, k, d=None): return l[l.index(k) + 1] if k in l else d
def one(args):
    c, region = args
    meta = json.loads(c.with_suffix('.unit.json').read_text())
    comp = meta['compile']; cv = opt(comp, '--compiler-version', '2.9-ee-991111'); G = opt(comp, '--small-data', '0')
    if opt(comp, '--language', 'c') != 'c' or not cv.startswith('2.9-ee-990721'): return None
    flags = [comp[i + 1] for i, x in enumerate(comp) if x == '--flag'] + [x.split('=', 1)[1] for x in comp if x.startswith('--flag=')]
    ii = out / f'{c.stem}.{region}.i'; s = out / f'{c.stem}.{region}.s'
    d = ['-DDW2_REGION=1'] if region == 'us' else []
    r = subprocess.run(['cpp', '-P', '-undef', '-nostdinc', *d, '-I', str(REPO / 'include'), '-I', str(c.parent), str(c), '-o', str(ii)], capture_output=True)
    if r.returncode: return None
    cc1 = VAR / f'ee-gcc2.9-{cv[7:]}' / 'lib/gcc-lib/ee/2.9-ee-990721/cc1'
    cmd = ([str(TC / 'qemu-i386'), str(cc1)] if cv != '2.9-ee-990721' else LOADER + [str(cc1)]) + ['-quiet', '-O2', '-G', G, *flags, str(ii), '-o', str(s)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    ii.unlink()
    if r.returncode or not s.exists(): return None
    hits = []; fn = None
    lines = s.read_text(errors='replace').splitlines()
    for i, l in enumerate(lines):
        m = re.match(r'^([A-Za-z_]\w*):', l)
        if m: fn = m.group(1)
        if re.match(r'\s+la\s', l):
            hits.append(f'{c.stem}.{region} {fn}: {l.strip()} || {lines[i+1].strip() if i+1 < len(lines) else ""}')
    s.unlink()
    return hits
units = []
for d in sys.argv[1:]:
    for c in sorted((REPO / d).rglob('*.c')):
        if c.with_suffix('.unit.json').exists():
            units.append((c, 'jp')); units.append((c, 'us'))
with ThreadPoolExecutor(10) as ex:
    for h in ex.map(one, units):
        for x in h or []: print(x)
