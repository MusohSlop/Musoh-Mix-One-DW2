import sys, json, subprocess
U = 'src/game_c/044_kanji/KMakeSp'
V = json.load(open(sys.argv[1])); body = V[sys.argv[2]]
txt = open('/home/dw2/wt/s2/' + U + '.c').read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1; b = txt.index('    if (mode)')
src = body if body.startswith('#include') else txt[:a] + body + txt[b:]
f = '/home/dw2/dw2-cache/s2/kk/%s.c' % sys.argv[2]; open(f, 'w').write(src)
r = subprocess.run(['python3', '/home/dw2/dw2-cache/s2/t.py', U, '--src', f], capture_output=True, text=True, cwd='/home/dw2/wt/s2')
print(r.stdout[-int(sys.argv[3]) if len(sys.argv) > 3 else -100000:])
