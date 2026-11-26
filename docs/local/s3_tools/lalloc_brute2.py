# brute2.py LREG LABEL WANT(r:h,...) LO HI [pairs]  single-insn moves within [LO,HI] that give WANT
import sys,re,io,contextlib,itertools
A=list(sys.argv); base,label=A[1],A[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
uids=[uid(x) for x in items if uid(x)]
lo,hi=uids.index(sys.argv[4]),uids.index(sys.argv[5]); rng=uids[lo:hi+1]
code=compile(open(r'%s'%(__file__.replace('brute2.py','sim2.py'))).read(),'sim2','exec')
def run(its):
    open('bt.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim2.py','bt.lreg',label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue()
    d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    return all(d.get(r)==h for r,h in want.items()), int(re.search(r'bad (\d+)',o).group(1))
def mv(its,a,b):
    its=list(its); ia=[k for k,x in enumerate(its) if uid(x)==a][0]; x=its.pop(ia)
    ib=[k for k,y in enumerate(its) if uid(y)==b][0]; its.insert(ib,x); return its
for a in rng:
    for b in rng:
        if a==b: continue
        ok,bad=run(mv(items,a,b))
        if ok: print('OK %s<%s bad %d'%(a,b,bad),flush=True)
if len(A)>6:
    print(run(items)); print(run(mv(mv(items,'261','183'),'221','225')))
