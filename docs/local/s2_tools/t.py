#!/usr/bin/env python3
"""s2 trial helper (guest).  t.py UNIT [--src FILE] [--cc1 PATH] [--as PATH|NAME] [--cv X] [--av Y]
   [--keep DIR] [--full] [--flag F]...
UNIT: repo-relative path without suffix (src/game_c/025_dispunit/InitDispList).
Compiles with the sidecar profile (overrides allowed), prints score/status and the diff."""
import argparse, hashlib, json, os, shutil, subprocess, sys, tempfile
from pathlib import Path
REPO = Path(os.environ.get('WT', '/home/dw2/wt/s2'))
TC = REPO / 'tools/ee-gcc'
ORIG = REPO / 'inputs/extracted/SLPM_620.05'
VAR = REPO / 'tools/ee-gcc-variants'
ASM = {'2.9-ee-991111': TC / 'ee/bin/as', '2.9-ee-991111a': VAR / 'ee-gcc2.9-991111a/ee/bin/as',
       '2.9-ee-991111-01': VAR / 'ee-gcc2.9-991111-01/ee/bin/as',
       '2.9-ee-991111-01-swap': VAR / 'ee-gcc2.9-991111-01-swap/ee/bin/as',
       '2.10-ee-001003-1': VAR / 'ee-gcc2.96/ee/bin/as'}
CC1 = {'2.9-ee-990721': VAR / 'ee-gcc2.9-990721/lib/gcc-lib/ee/2.9-ee-990721/cc1',
       '2.9-ee-991111': TC / 'lib/gcc-lib/ee/2.9-ee-991111/cc1',
       '2.9-ee-991111-01': VAR / 'ee-gcc2.9-991111-01/lib/gcc-lib/ee/2.9-ee-991111-01/cc1',
       '2.9-ee-990721-divnop': VAR / 'ee-gcc2.9-990721-divnop/lib/gcc-lib/ee/2.9-ee-990721/cc1',
       '2.9-ee-990721-shortloop': VAR / 'ee-gcc2.9-990721-shortloop/lib/gcc-lib/ee/2.9-ee-990721/cc1',
       '2.9-ee-990721-shortloop-recount': VAR / 'ee-gcc2.9-990721-shortloop-recount/lib/gcc-lib/ee/2.9-ee-990721/cc1',
       '2.9-ee-990721-olddor': VAR / 'ee-gcc2.9-990721-olddor/lib/gcc-lib/ee/2.9-ee-990721/cc1',
       '2.9-ee-990721-divnop-olddor': VAR / 'ee-gcc2.9-990721-divnop-olddor/lib/gcc-lib/ee/2.9-ee-990721/cc1'}
LOADER = [str(TC / 'qemu-i386'), str(TC / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(TC / 'runtime/usr/lib32')]
STATIC = {'2.9-ee-990721-olddor', '2.9-ee-990721-divnop-olddor', '2.9-ee-990721-divnop', '2.9-ee-990721-shortloop', '2.9-ee-990721-shortloop-recount', '2.9-ee-991111-01-swap'}


def opt(lst, key, default=None):
    return lst[lst.index(key) + 1] if key in lst else default


def run_tool(path, args, static):
    cmd = ([str(TC / 'qemu-i386'), str(path)] if static else LOADER + [str(path)]) + args
    return subprocess.run(cmd, capture_output=True, text=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('--src')
    ap.add_argument('--cc1')
    ap.add_argument('--cv')
    ap.add_argument('--av')
    ap.add_argument('--flag', action='append', default=[])
    ap.add_argument('--noflags', action='store_true')
    ap.add_argument('--keep')
    ap.add_argument('--full', action='store_true')
    ap.add_argument('--quiet', action='store_true')
    ap.add_argument('--dump', action='append', default=[], help='cc1 -d letters')
    a = ap.parse_args()
    unit = REPO / a.unit
    meta = json.loads(unit.with_suffix('.unit.json').read_text())
    comp = meta['compile']
    cv = a.cv or opt(comp, '--compiler-version', '2.9-ee-991111')
    av = a.av or opt(comp, '--assembler-version', '2.9-ee-991111')
    G = opt(comp, '--small-data', '0')
    flags = [comp[i + 1] for i, x in enumerate(comp) if x == '--flag'] + [x.split('=', 1)[1] for x in comp if x.startswith('--flag=')]
    if a.noflags:
        flags = []
    flags += a.flag
    lang = opt(comp, '--language', 'c')
    src = Path(a.src) if a.src else unit.with_suffix('.cpp' if lang == 'c++' else '.c')
    work = Path(a.keep) if a.keep else Path(tempfile.mkdtemp(prefix='t_', dir='/home/dw2/dw2-cache/s2/tmp'))
    work.mkdir(parents=True, exist_ok=True)
    ii = work / ('x.ii' if lang == 'c++' else 'x.i')
    cmd = ['cpp', '-P', '-undef', '-nostdinc', '-I', str(REPO / 'include'), '-I', str(unit.parent), str(src), '-o', str(ii)]
    subprocess.run(cmd, check=True)
    s = work / 'x.s'
    o = work / 'x.o'
    if a.cc1:
        cc1, static = Path(a.cc1), True
    else:
        cc1, static = CC1[cv], cv in STATIC
    fe = cc1 if lang == 'c' else cc1.with_name('cc1plus')
    d = ['-d' + ''.join(a.dump)] if a.dump else []
    r = run_tool(fe, ['-quiet', '-O2', '-G', G, *flags, *d, str(ii), '-o', str(s)], static)
    if r.returncode:
        print('COMPILE FAIL', r.stderr[-2000:]); sys.exit(2)
    asp = Path(av) if '/' in av else ASM[av]
    r = run_tool(asp, ['-G', G, '-o', str(o), str(s)], av in STATIC or '/' in av)
    if r.returncode:
        print('ASM FAIL', r.stderr[-2000:]); sys.exit(2)
    sym = Path(a.unit).name
    addr = meta['functions'][0]
    extra = ['--relocate'] if '--relocate' in meta.get('check', []) else []
    if meta.get('bindings'):
        extra += ['--bindings', str(REPO / meta['bindings'])]
    names = meta.get('symbols') or [meta.get('symbol')]
    if names == [None]:
        byaddr = {}
        for line in (REPO / 'functions.csv').read_text().splitlines()[1:]:
            parts = line.split(',')
            if len(parts) > 1:
                byaddr[parts[1].lower()] = parts[0]
        names = [byaddr.get(fa.lower(), sym) for fa in meta['functions']]
    for i, fa in enumerate(meta['functions']):
        nm = names[i] if i < len(names) else sym
        dcmd = [sys.executable, str(REPO / 'tools/diff.py'), str(o), '--symbol', nm, '--original-address', fa, *extra]
        if not a.full:
            dcmd += ['--context', '3']
        dr = subprocess.run(dcmd, capture_output=True, text=True, cwd=REPO)
        out = dr.stdout + dr.stderr
        lines = out.splitlines()
        if a.quiet:
            print(nm, next((l for l in lines if l.startswith('score')), lines[-1] if lines else '?'))
        else:
            print(out)
    if not a.keep:
        shutil.rmtree(work)


main()
