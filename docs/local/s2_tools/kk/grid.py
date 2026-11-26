#!/usr/bin/env python3
"""grid.py VARIANTS.json OUT.txt [N]: each variant is the region text between the KPutsSetRGBAll line and `if (mode)`
(or a full file if it starts with #include). Scores with t.py, N workers, prints sorted (score, size, name)."""
import sys, json, re, os, subprocess
from concurrent.futures import ThreadPoolExecutor
U = 'src/game_c/044_kanji/KMakeSp'
V = json.load(open(sys.argv[1])); out = sys.argv[2]; N = int(sys.argv[3]) if len(sys.argv) > 3 else 12
txt = open('/home/dw2/wt/s2/' + U + '.c').read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1; b = txt.index('    if (mode)')
D = '/home/dw2/dw2-cache/s2/kk/tmp'; os.makedirs(D, exist_ok=True)
def run(item):
    name, body = item
    src = body if body.startswith('#include') else txt[:a] + body + txt[b:]
    f = '%s/%s.c' % (D, name); open(f, 'w').write(src)
    r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', f], capture_output=True, text=True, cwd='/home/dw2/wt/s2')
    os.remove(f)
    sc = re.findall(r'score (\d+)', r.stdout); sz = re.findall(r'compiled size (\d+)', r.stdout)
    m = 'MATCH' in r.stdout and 'MISMATCH' not in r.stdout
    return (0 if m else (int(sc[0]) if sc else 10**6), sz[0] if sz else '?', name)
with ThreadPoolExecutor(N) as ex: res = sorted(ex.map(run, V.items()))
open(out, 'w').write('\n'.join('%d %s %s' % r for r in res) + '\n')
print('\n'.join('%d %s %s' % r for r in res[:25]))
