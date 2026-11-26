import sys, json
U = '/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c'
V = json.load(open(sys.argv[1])); body = V[sys.argv[2]]
txt = open(U).read()
a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1; b = txt.index('    if (mode)')
open(sys.argv[3], 'w').write(body if body.startswith('#include') else txt[:a] + body + txt[b:])
