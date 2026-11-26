import itertools, os, sys
src = open(sys.argv[1]).read()
out = sys.argv[2]
block = """        sprite->vertex[1].xyz.z = zz;
        sprite->vertex[2].xyz.z = zz;
        height = size / gResV_div;
        sprite->vertex[0].xyz.z = zz;
        sprite->vertex[3].xyz.z = zz;
"""
assert block in src
st = {'h': "        height = size / gResV_div;\n"}
for i in range(4): st[str(i)] = "        sprite->vertex[%d].xyz.z = zz;\n" % i
zzl = "    zz = 65535; // FAKEMATCH:\n"
assert zzl in src
bar = '    __asm__("" : "=m"(sprite->vertex[0].xyz.z)); // FAKEMATCH:\n'
assert bar in src
n = 0
for zp in sys.argv[3].split(','):
    for p in itertools.permutations('h0123'):
        s = src.replace(block, ''.join(st[c] for c in p))
        if zp == 'A':  # after the =m asm
            s = s.replace(zzl, '').replace(bar, bar + zzl)
        d = os.path.join(out, zp)
        os.makedirs(d, exist_ok=True)
        open(os.path.join(d, zp + ''.join(p) + '.c'), 'w').write(s)
        n += 1
print(n)
