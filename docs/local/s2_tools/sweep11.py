#!/usr/bin/env python3
"""sweep.py OUT.jsonl [CC1DIR]: compile every 990721-family unit with the o8 observation cc1 and record
the reload deletion events (OBS lines) per unit. One compile at a time."""
import json, os, subprocess, sys, tempfile
from pathlib import Path
REPO = Path('/home/dw2/wt/s2')
TC = REPO / 'tools/ee-gcc'
out = Path(sys.argv[1])
cdir = Path(sys.argv[2] if len(sys.argv) > 2 else '/home/dw2/dw2-cache/s2/bld/o8/gcc')
FAM = {'2.9-ee-990721', '2.9-ee-990721-divnop', '2.9-ee-990721-olddor', '2.9-ee-990721-divnop-olddor'}
def opt(l, k, d=None):
    return l[l.index(k) + 1] if k in l else d
units = sorted(REPO.glob('src/**/*.unit.json'))
work = Path(tempfile.mkdtemp(prefix='sw_', dir='/home/dw2/dw2-cache/s2/tmp'))
n = 0
done = set()
if out.exists():
    done = {json.loads(l)['unit'] for l in out.open()}
with out.open('a') as fo:
    for uj in units:
        meta = json.loads(uj.read_text())
        comp = meta['compile']
        cv = opt(comp, '--compiler-version', '2.9-ee-991111')
        if cv not in FAM:
            continue
        lang = opt(comp, '--language', 'c')
        G = opt(comp, '--small-data', '0')
        flags = [x.split('=', 1)[1] for x in comp if x.startswith('--flag=')] + \
                [comp[i + 1] for i, x in enumerate(comp) if x == '--flag']
        base = Path(str(uj)[:-len('.unit.json')])
        if str(base.relative_to(REPO)) in done:
            continue
        src = base.with_suffix('.cpp' if lang == 'c++' else '.c')
        ii = work / ('x.ii' if lang == 'c++' else 'x.i')
        r = subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I', str(REPO / 'include'), '-I', str(uj.parent), str(src), '-o', str(ii)],
                           capture_output=True, text=True)
        if r.returncode:
            fo.write(json.dumps({'unit': str(base.relative_to(REPO)), 'err': 'cpp'}) + '\n'); continue
        env = dict(os.environ, DW2_NOEQOUT='1', DW2_NOEQOUT_KEEP='1', DW2_EQP='1')
        if cv != '2.9-ee-990721-olddor':
            env['DW2_P07OFF'] = '1'
        fe = cdir / ('cc1plus' if lang == 'c++' else 'cc1')
        r = subprocess.run([str(TC / 'qemu-i386'), str(fe), '-quiet', '-O2', '-G', G, *flags, str(ii), '-o', str(work / 'x.s')],
                           capture_output=True, encoding='utf-8', errors='replace', env=env)
        ev = [l for l in r.stderr.splitlines() if l.startswith('EQOUT')]
        fo.write(json.dumps({'unit': str(base.relative_to(REPO)), 'cv': cv, 'state': meta.get('state'), 'rc': r.returncode, 'ev': ev}) + '\n')
        fo.flush()
        n += 1
print('done', n)
