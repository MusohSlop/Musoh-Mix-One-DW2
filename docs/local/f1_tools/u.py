#!/usr/bin/env python3
"""f1 US trial helper (guest).  u.py SRC SYM ADDR [--cc1 PATH] [--cv V] [--av V] [--keep DIR] [--flag F]... [--full]
Preprocesses SRC with -DDW2_REGION=1, compiles (-O2 -G 8), assembles, and diffs against SLUS_200.79 at ADDR.
Diagnostic only; the gate decides."""
import argparse, os, subprocess, sys, tempfile, shutil
from pathlib import Path
REPO = Path(os.environ.get('WT', '/home/dw2/wt/f1'))
TC = REPO / 'tools/ee-gcc'
VAR = REPO / 'tools/ee-gcc-variants'
ORIGS = {'us': ('SLUS_200.79', '1'), 'eu': ('SLES_500.57', '2'), 'jp': ('SLPM_620.05', '0'), 'fr': ('SLES_500.58', '3'), 'de': ('SLES_500.59', '4')}
ORIG = None
ASM = {'2.9-ee-991111-01-swap': VAR / 'ee-gcc2.9-991111-01-swap/ee/bin/as',
       '2.10-ee-001003-1': VAR / 'ee-gcc2.96/ee/bin/as'}
ASTATIC = {'2.9-ee-991111-01-swap'}
LOADER = [str(TC / 'qemu-i386'), str(TC / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(TC / 'runtime/usr/lib32')]


def cc1_path(cv):
    return VAR / f'ee-gcc{cv[:3]}-{cv[7:]}' / 'lib/gcc-lib/ee/2.9-ee-990721/cc1'


def run_tool(path, args, static, env=None):
    cmd = ([str(TC / 'qemu-i386'), str(path)] if static else LOADER + [str(path)]) + args
    return subprocess.run(cmd, capture_output=True, text=True, env=env)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('sym'); ap.add_argument('addr')
    ap.add_argument('--cc1'); ap.add_argument('--cv', default='2.9-ee-990721')
    ap.add_argument('--av', default='2.10-ee-001003-1')
    ap.add_argument('--flag', action='append', default=[])
    ap.add_argument('--keep'); ap.add_argument('--full', action='store_true')
    ap.add_argument('--quiet', action='store_true'); ap.add_argument('--G', default='8')
    ap.add_argument('--inc', action='append', default=[]); ap.add_argument('--region', default='us'); ap.add_argument('--bindings')
    a = ap.parse_args()
    work = Path(a.keep).resolve() if a.keep else Path(tempfile.mkdtemp(prefix='u_', dir='/home/dw2/dw2-cache/f1/tmp'))
    work.mkdir(parents=True, exist_ok=True)
    src = Path(a.src)
    ii = work / 'x.i'
    if src.suffix == '.i':
        shutil.copy(src, ii)
    else:
        inc = []
        for d in a.inc:
            inc += ['-I', d]
        subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-DDW2_REGION=' + ORIGS[a.region][1], '-I', str(REPO / 'include'), *inc,
                        '-x', 'c', str(src), '-o', str(ii)], check=True)
    s = work / 'x.s'; o = work / 'x.o'
    if a.cc1:
        cc1, static = Path(a.cc1), True
    else:
        cc1 = VAR / ('ee-gcc' + a.cv.replace('-ee', '')) / 'lib/gcc-lib/ee/2.9-ee-990721/cc1'; static = a.cv != '2.9-ee-990721'
    r = run_tool(cc1, ['-quiet', '-O2', '-G', a.G, *a.flag, str(ii), '-o', str(s)], static)
    if r.returncode:
        print('COMPILE FAIL', r.stderr[-3000:]); sys.exit(2)
    if r.stderr.strip() and not a.quiet:
        print(r.stderr[-1500:])
    r = run_tool(ASM[a.av], ['-G', a.G, '-o', str(o), str(s)], a.av in ASTATIC)
    if r.returncode:
        print('ASM FAIL', r.stderr[-2000:]); sys.exit(2)
    dcmd = [sys.executable, str(REPO / 'tools/diff.py'), str(o), '--symbol', a.sym, '--original', str(REPO / 'inputs/extracted' / ORIGS[a.region][0]),
            '--original-address', a.addr, '--relocate'] + (['--bindings', a.bindings] if a.bindings else [])
    if not a.full:
        dcmd += ['--context', '3']
    dr = subprocess.run(dcmd, capture_output=True, text=True, cwd=REPO)
    out = dr.stdout + dr.stderr
    lines = out.splitlines()
    if a.quiet:
        print(next((l for l in lines if l.startswith('score')), lines[-1] if lines else '?'))
    else:
        print(out)
    if not a.keep:
        shutil.rmtree(work)


main()
