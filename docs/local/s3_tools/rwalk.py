# rwalk.py LREG LABEL WANT K N SEED : random dependency-respecting adjacent swaps (K per trial, N trials), sim2 check
import sys,re,io,contextlib,random
base,label=sys.argv[1],sys.argv[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
K,N=int(sys.argv[4]),int(sys.argv[5]); random.seed(int(sys.argv[6]))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
deps={}
for it in items:
    u=uid(it)
    if u: deps[u]=set(re.findall(r'insn_list(?::\w+)? (\d+)',it))
code=compile(open(r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools\lalloc_sim2.py').read(),'sim2','exec')
def run(its):
    open('rw.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim2.py','rw.lreg',label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue()
    d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    return all(d.get(r)==h for r,h in want.items()), int(re.search(r'bad (\d+)',o).group(1))
idx=[k for k,x in enumerate(items) if uid(x) and not x.startswith('(jump') and not x.startswith('(call')]
seen=set()
for n in range(N):
    its=list(items); moved=[]
    for _ in range(K):
        for _t in range(50):
            p=random.randrange(len(idx)-1); a,b=idx[p],idx[p+1]
            ua,ub=uid(its[a]),uid(its[b])
            if b!=a+1: continue
            if ua in deps.get(ub,()) : continue
            its[a],its[b]=its[b],its[a]; moved.append(ub+'<'+ua); break
    ok,bad=run(its)
    if ok and bad<=int(sys.argv[7] if len(sys.argv)>7 else 5):
        key=' '.join(moved)
        if key not in seen: seen.add(key); print('OK bad',bad,key,flush=True)
