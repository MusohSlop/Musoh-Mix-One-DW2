#!/usr/bin/env python3
"""grid.py VARIANTS.json OUT.txt [N] [CV]: like kk/grid.py; variants are region bodies or full files; CV = compiler profile."""
import sys, json, re, os, subprocess
from concurrent.futures import ThreadPoolExecutor
U = 'src/game_c/044_kanji/KMakeSp'
V = json.load(open(sys.argv[1])); out = sys.argv[2]; N = int(sys.argv[3]) if len(sys.argv) > 3 else 12
CV = sys.argv[4] if len(sys.argv) > 4 else None
txt = open('/home/dw2/wt/s2/' + U + '.c').read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1; b = txt.index('    if (mode)')
D = '/home/dw2/dw2-cache/s2/kl/tmp'; os.makedirs(D, exist_ok=True)
def run(item):
    name, body = item
    src = body if body.startswith('#include') else txt[:a] + body + txt[b:]
    f = '%s/%s.c' % (D, name); open(f, 'w').write(src)
    cmd = ['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', f] + (['--cv', CV] if CV else [])
    r = subprocess.run(cmd, capture_output=True, text=True, cwd='/home/dw2/wt/s2')
    os.remove(f)
    sc = re.findall(r'score (\d+)', r.stdout); sz = re.findall(r'compiled size (\d+)', r.stdout)
    fr = re.findall(r'addiu sp,sp,-(\d+)', r.stdout)
    m = 'MATCH' in r.stdout and 'MISMATCH' not in r.stdout
    return (0 if m else (int(sc[0]) if sc else 10**6), sz[0] if sz else '?', fr[1] if len(fr) > 1 else '?', name)
with ThreadPoolExecutor(N) as ex: res = sorted(ex.map(run, V.items()))
open(out, 'w').write('\n'.join('%d %s f%s %s' % r for r in res) + '\n')
print('\n'.join('%d %s f%s %s' % r for r in res[:30]))
