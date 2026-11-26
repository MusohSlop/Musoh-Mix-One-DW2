"""gen.py BASE.c OUTDIR SPEC.py: SPEC defines VARIANTS = {name: [(old, new), ...]}; each variant applies its
replacements (each old must occur exactly once) to BASE and writes OUTDIR/name.c, then uploads them to guest
/home/dw2/dw2-cache/s2/r128/<OUTDIR basename>/ (cleared first)."""
import sys, os, itertools
sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s2\docs\wf'); import vm
base = open(sys.argv[1], newline='').read(); out = sys.argv[2]; ns = {}
exec(open(sys.argv[3]).read(), ns)
os.makedirs(out, exist_ok=True)
for f in os.listdir(out): os.remove(os.path.join(out, f))
for name, reps in ns['VARIANTS'].items():
    t = base
    for old, new in reps:
        if t.count(old) != 1: raise SystemExit('%s: %r occurs %d times' % (name, old, t.count(old)))
        t = t.replace(old, new)
    open(os.path.join(out, name + '.c'), 'w', newline='\n').write(t)
g = '/home/dw2/dw2-cache/s2/r128/' + os.path.basename(out.rstrip('/\\'))
vm.run('rm -rf %s && mkdir -p %s' % (g, g))
import subprocess, tarfile, io
tf = os.path.abspath(os.path.basename(out.rstrip('/\\')) + '.tar')
with tarfile.open(tf, 'w') as z:
    for f in os.listdir(out): z.add(os.path.join(out, f), f)
vm.put(tf, g + '/')
vm.run('cd %s && tar xf %s.tar && rm %s.tar' % (g, os.path.basename(out), os.path.basename(out)))
print(len(ns['VARIANTS']), 'variants ->', g)
