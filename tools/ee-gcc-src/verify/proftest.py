#!/usr/bin/env python3
"""Rebuild unit sidecars through compile.py with profile overrides; report diff.py scores.
usage: proftest.py OUTDIR [--cv X] [--av Y] [--only-exact] [--sub-div] SIDECAR...
Runs in DW2_ROOT (default main checkout) with DW2_EE_TOOLCHAIN from env; compile.py = COMPILE env or the worktree copy."""
import argparse, json, os, pathlib, re, subprocess, sys, concurrent.futures as cf
ROOT = pathlib.Path(os.environ.get('DW2_ROOT', pathlib.Path(__file__).resolve().parents[3]))
COMPILE = os.environ.get('COMPILE', str(pathlib.Path(__file__).resolve().parents[2] / 'ee-gcc/compile.py'))
ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('--cv'); ap.add_argument('--av')
ap.add_argument('--only-exact', action='store_true'); ap.add_argument('--no-compile', action='store_true'); ap.add_argument('-j', type=int, default=2); ap.add_argument('sidecars', nargs='+')
a = ap.parse_args(); out = pathlib.Path(a.out); out.mkdir(parents=True, exist_ok=True)
tm = json.loads((ROOT/'config/tu_map.json').read_text())
names = {int(f['address'], 16): f['name'] for u in tm['units'] for f in u['functions']}
def one(sc):
    d = json.loads(pathlib.Path(sc).read_text())
    if a.only_exact and d.get('state') not in ('exact',): return None
    c = list(d['compile'])
    for flag, val in (('--compiler-version', a.cv), ('--assembler-version', a.av)):
        if val:
            if flag in c: c[c.index(flag)+1] = val
            else: c += [flag, val]
    src = pathlib.Path(sc[:-len('.unit.json')] + '.c')
    if not src.exists():
        cc = pathlib.Path(sc[:-len('.unit.json')] + '.cpp')
        src = cc if cc.exists() else src
    tag = src.parent.name + '_' + src.stem; o = out/(tag + '.o')
    env = dict(os.environ); env.setdefault('DW2_EE_TOOLCHAIN', str(ROOT/'tools/ee-gcc'))
    text = src.read_text(errors='replace')
    if not a.no_compile and re.search(r'^\s*#', text, re.M):
        ii = out/(tag + ('.ii' if src.suffix == '.cpp' else '.i'))
        subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', str(ROOT/'include'), str(src), '-o', str(ii)], check=True)
        src = ii
    p = subprocess.run([sys.executable, COMPILE, str(src), '-o', str(o), *c], capture_output=True, text=True, env=env) if not a.no_compile else None
    if p and p.returncode: return (sc, d.get('state'), 'compile-fail', p.stderr[-200:].replace('\n', ' '))
    res = []
    for addr in d.get('functions') or []:
        q = subprocess.run([sys.executable, str(ROOT/'tools/diff.py'), '--symbol', names[int(addr, 16)], '--score-only', *d.get('check', []),
                            *(['--bindings', str(ROOT/d['bindings'])] if d.get('bindings') else []), str(o)], capture_output=True, text=True, cwd=ROOT)
        m = re.search(r'(\d+)\s*$', q.stdout); res.append(int(m.group(1)) if m else -1)
    return (sc, d.get('state'), d.get('score'), res)
with cf.ThreadPoolExecutor(a.j) as ex:
    for r in ex.map(one, a.sidecars):
        if r: print(*r, flush=True)
