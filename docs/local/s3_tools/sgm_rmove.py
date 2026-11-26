# rmove.py LREG LABEL WANT K N SEED : random long-range dependency-legal moves, sim3 check of WANT
import sys,re,io,contextlib,random
base,label=sys.argv[1],sys.argv[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
TF='rm3_'+sys.argv[6]+'.lreg'; K,N=int(sys.argv[4]),int(sys.argv[5]); random.seed(int(sys.argv[6]))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
deps={}
for it in items:
    u=uid(it)
    if u: deps[u]=set(re.findall(r'insn_list(?::\w+)? (\d+)',it))
code=compile(open(r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools\ls5_sim3.py').read(),'sim3','exec')
def run(its):
    open(TF,'w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim3.py',TF,label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue()
    d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    return all(d.get(r)==h for r,h in want.items()), d
first=[k for k,x in enumerate(items) if uid(x)][0]+1  # keep first asm (262) at head
def order(its): return [uid(x) for x in its if uid(x)]
seen=set()
for n in range(N):
    its=list(items); moved=[]
    for _ in range(K):
        k=random.randrange(first,len(its))
        u=uid(its[k])
        if not u: continue
        x=its.pop(k)
        us=[uid(y) for y in its]
        lo=max([p for p,v in enumerate(us) if v in deps[u]]+[first-1])+1
        hi=min([p for p,v in enumerate(us) if v and u in deps.get(v,())]+[len(its)])
        p=random.randint(lo,hi); its.insert(p,x)
        nb=uid(its[p+1]) if p+1<len(its) else 'END'
        moved.append(u+'<'+str(nb))
    ok,d=run(its)
    if ok:
        key=' '.join(order(its))
        if key not in seen: seen.add(key); print('OK',' '.join(moved),'|',key,flush=True)
