#!/usr/bin/env python3
"""Compare .s output of a reference cc1 (preserved, under qemu) and a candidate cc1 over unit sidecars.
usage: cc1cmp.py REF_CC1 CAND_CC1 OUTDIR [--filter-cv VERSION] [--cand-flag F] [--lang c|c++] [-j N] SIDECAR...
--lang c++ compares cc1plus binaries on the C++ sidecars (.cpp sources). A bare .c/.cpp path instead of a
sidecar is compiled with --bare-flags (default: -O2 -G 8, plus -fno-exceptions for C++).
"""
import argparse, json, pathlib, subprocess, concurrent.futures as cf, sys, os
T = pathlib.Path(os.environ.get('DW2_EE_TOOLCHAIN', pathlib.Path(__file__).resolve().parents[2] / 'ee-gcc'))
RUN = [str(T/'qemu-i386'), str(T/'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(T/'runtime/usr/lib32')]
ap = argparse.ArgumentParser()
ap.add_argument('ref'); ap.add_argument('cand'); ap.add_argument('out')
ap.add_argument('--filter-cv', action='append'); ap.add_argument('--cand-flag', action='append', default=[])
ap.add_argument('--ref-native', action='store_true'); ap.add_argument('--cand-qemu', action='store_true')
ap.add_argument('--lang', default='c', choices=('c', 'c++')); ap.add_argument('--bare-flags')
ap.add_argument('-j', type=int, default=2); ap.add_argument('sidecars', nargs='+')
a = ap.parse_args()
out = pathlib.Path(a.out); out.mkdir(parents=True, exist_ok=True)
def flags(sc):
    if not sc.endswith('.unit.json'):
        fl = (a.bare_flags or ('-O2 -G 8' + (' -fno-exceptions' if a.lang == 'c++' else ''))).split()
        G = fl[fl.index('-G')+1]; opt = next(x for x in fl if x.startswith('-O'))
        return None, 'bare', opt, [x for x in fl if x not in (opt, '-G', G)], G, a.lang
    d = json.loads(pathlib.Path(sc).read_text()); c = d.get('compile', [])
    cv = c[c.index('--compiler-version')+1] if '--compiler-version' in c else '2.9-ee-991111'
    opt, fl, G, lang = '-O2', [], '0', 'c'
    i = 0
    while i < len(c):
        x = c[i]
        if x == '--small-data': G = c[i+1]; i += 1
        elif x == '--language': lang = c[i+1]; i += 1
        elif x in ('--compiler-version', '--assembler-version'): i += 1
        elif x.startswith('--opt='): opt = x[6:]
        elif x.startswith('--flag='): fl.append(x[7:])
        elif x.startswith('--asm-flag='): pass
        i += 1
    return cv, d.get('state'), opt, fl, G, lang
def one(sc):
    cv, state, opt, fl, G, lang = flags(sc)
    if a.filter_cv and cv is not None and cv not in a.filter_cv: return None
    if lang != a.lang: return None
    src = pathlib.Path(sc[:-len('.unit.json')] + ('.cpp' if lang == 'c++' else '.c')) if sc.endswith('.unit.json') else pathlib.Path(sc)
    if not src.exists(): return (sc, 'nosrc')
    tag = str(src).replace('/', '_')
    import re
    if re.search(r'^\s*#', src.read_text(errors='replace'), re.M):
        i_ = out/(tag+('.ii' if lang == 'c++' else '.i')); subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', os.path.join(os.environ.get('DW2_ROOT', str(pathlib.Path(__file__).resolve().parents[3])), 'include'), str(src), '-o', str(i_)], check=True); src = i_
    r = []
    for name, cc1, native, extra in (('ref', a.ref, a.ref_native, []), ('cand', a.cand, not a.cand_qemu, a.cand_flag)):
        s = out/(tag+'.'+name+'.s')
        cmd = ([] if native else RUN) + [cc1, '-quiet', opt, '-G', G, *fl, *extra, str(src), '-o', str(s)]
        p = subprocess.run(cmd, capture_output=True, timeout=600)
        text = b'\n'.join(l for l in s.read_bytes().split(b'\n') if not l.startswith(b'\t.file')) if s.exists() else b''
        # C++ file-scope names without a global object to key on (_GLOBAL_$F$ EH tables) end in 6 random chars.
        text = re.sub(rb'(_GLOBAL_\$[A-Z]\$[^\s:,]*?)[A-Za-z0-9_]{6}(?=[\s:,]|$)', rb'\1XXXXXX', text, flags=re.M)
        # ICE messages carry the build's __FILE__ (preserved: ../../src/gcc/..., rebuilt: ../src/gcc/...).
        r.append((p.returncode, text, p.stderr.replace(b'../../src/', b'../src/')))
    if r[0][0] or r[1][0]: return (sc, 'rc %d %d%s' % (r[0][0], r[1][0], ' same-stderr' if r[0][2] == r[1][2] else ''), state)
    return (sc, 'same' if r[0][1] == r[1][1] else 'DIFF', state)
with cf.ThreadPoolExecutor(a.j) as ex:
    res = [x for x in ex.map(one, a.sidecars) if x]
import collections
print(collections.Counter((x[1], x[2] if len(x) > 2 else None) for x in res))
for x in res:
    if x[1] != 'same': print(*x)
