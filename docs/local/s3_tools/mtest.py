# mtest.py LREG LABEL WANT "a<b c<d" ... : apply moves (a just before b), print sim result per move set
import sys,re,io,contextlib
base,label=sys.argv[1],sys.argv[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
code=compile(open(r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools\lalloc_sim2.py').read(),'sim2','exec')
def run(its):
    open('mt.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim2.py','mt.lreg',label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue()
    d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    return all(d.get(r)==h for r,h in want.items()), int(re.search(r'bad (\d+)',o).group(1)), o
def mv(its,a,b):
    its=list(its); ia=[k for k,x in enumerate(its) if uid(x)==a][0]; x=its.pop(ia)
    ib=[k for k,y in enumerate(its) if uid(y)==b][0]; its.insert(ib,x); return its
A=sys.argv[4:]; verbose=False
if A and A[0]=='-v': verbose=True; A=A[1:]
for ms in A:
    its=items
    for m in ms.split():
        a,b=m.split('<'); its=mv(its,a,b)
    ok,bad,o=run(its); print(ok,bad,ms)
    if verbose: print('\n'.join(l for l in o.splitlines() if not l.startswith('D ')))
