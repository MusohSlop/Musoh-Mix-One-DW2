#!/usr/bin/env python3
"""scmp.py OUT.tsv NEWDIR [CV]: for every unit on compiler CV (default 2.9-ee-990721), compile with the
pinned cc1/cc1plus and with NEWDIR's, and record whether the .s differs (ignoring .file/.ident)."""
import json, subprocess, sys, tempfile
from pathlib import Path
REPO = Path('/home/dw2/wt/s2'); TC = REPO / 'tools/ee-gcc'; VAR = REPO / 'tools/ee-gcc-variants'
out = Path(sys.argv[1]); new = Path(sys.argv[2]); CV = sys.argv[3] if len(sys.argv) > 3 else '2.9-ee-990721'
OLD = {'2.9-ee-990721': (VAR / 'ee-gcc2.9-990721/lib/gcc-lib/ee/2.9-ee-990721', False),
       '2.9-ee-990721-divnop': (VAR / 'ee-gcc2.9-990721-divnop/lib/gcc-lib/ee/2.9-ee-990721', True),
       '2.9-ee-990721-olddor': (VAR / 'ee-gcc2.9-990721-olddor/lib/gcc-lib/ee/2.9-ee-990721', True),
       '2.9-ee-990721-divnop-olddor': (VAR / 'ee-gcc2.9-990721-divnop-olddor/lib/gcc-lib/ee/2.9-ee-990721', True)}
LOADER = [str(TC / 'qemu-i386'), str(TC / 'runtime/usr/lib32/ld-linux.so.2'), '--library-path', str(TC / 'runtime/usr/lib32')]
def opt(l, k, d=None):
    return l[l.index(k) + 1] if k in l else d
def run(exe, static, args):
    cmd = ([str(TC / 'qemu-i386'), str(exe)] if static else LOADER + [str(exe)]) + args
    return subprocess.run(cmd, capture_output=True, encoding='utf-8', errors='replace')
def clean(p):
    return [l for l in Path(p).read_text(errors='replace').splitlines() if not l.lstrip().startswith(('.file', '.ident'))]
work = Path(tempfile.mkdtemp(prefix='sc_', dir='/home/dw2/dw2-cache/s2/tmp'))
olddir, oldstatic = OLD[CV]
with out.open('w') as fo:
    for uj in sorted(REPO.glob('src/**/*.unit.json')):
        meta = json.loads(uj.read_text()); comp = meta['compile']
        if opt(comp, '--compiler-version', '2.9-ee-991111') != CV:
            continue
        lang = opt(comp, '--language', 'c'); G = opt(comp, '--small-data', '0')
        flags = [x.split('=', 1)[1] for x in comp if x.startswith('--flag=')] + [comp[i + 1] for i, x in enumerate(comp) if x == '--flag']
        base = Path(str(uj)[:-len('.unit.json')]); src = base.with_suffix('.cpp' if lang == 'c++' else '.c')
        ii = work / ('x.ii' if lang == 'c++' else 'x.i')
        subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', str(REPO / 'include'), '-I', str(uj.parent), str(src), '-o', str(ii)], check=True)
        fe = 'cc1plus' if lang == 'c++' else 'cc1'
        a = run(olddir / fe, oldstatic, ['-quiet', '-O2', '-G', G, *flags, str(ii), '-o', str(work / 'a.s')])
        b = run(new / fe, True, ['-quiet', '-O2', '-G', G, *flags, str(ii), '-o', str(work / 'b.s')])
        if a.returncode or b.returncode:
            res = f'fail{a.returncode}/{b.returncode}'
        else:
            res = 'same' if clean(work / 'a.s') == clean(work / 'b.s') else 'diff'
        fo.write(f'{base.relative_to(REPO)}\t{meta.get("state")}\t{lang}\t{res}\n'); fo.flush()
print('done')
