# haifa-like list scheduler sim for one block + ls3 allocation check, random tie-breaks
import re,sys,random,os,subprocess,importlib.util
sched=open(sys.argv[1]).read(); lreg=sys.argv[2]; tgt=sys.argv[3]; N=int(sys.argv[4])
i=sched.index(';;   --- Region Dependences --- b 4 bb 0'); j=sched.index('Ready list initially',i)
T={}
for m in re.finditer(r';;\s+(\d+)\s+(-?\d+)\s+\d+\s+\d+\s+(\d+)\s+(\d+)\s+\d+ - +\d+\s+(\w+)\s*:([^\n]*)',sched[i:j]):
    u=int(m.group(1)); T[u]=dict(prio=int(m.group(3)),cost=int(m.group(4)),unit=m.group(5),succ=[int(x) for x in m.group(6).split()])
L=open(lreg).read()
anti=set()
for u in T:
    mm=re.search(r'^\((?:insn|jump_insn|call_insn)[^ ]* %d .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note|barrier))'%u,L,re.S|re.M)
    for a in re.findall(r'insn_list:REG_DEP_(?:ANTI|OUTPUT) (\d+)',mm.group(0)): anti.add((int(a),u))
W={}
for u in T:
    mm=re.search(r'^\((?:insn|jump_insn|call_insn)[^ ]* %d .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note|barrier))'%u,L,re.S|re.M).group(0)
    pe=mm.find('(expr_list:REG_'); pat=mm if pe<0 else mm[:pe]; notes='' if pe<0 else mm[pe:]
    ns=len(re.findall(r'\(set \(reg',pat)); nd=len(re.findall(r'REG_DEAD \(reg',notes))
    W[u]=ns-nd
pred={u:[] for u in T}
for u,d in T.items():
    for s in d['succ']: pred[s].append(u)
def run(key):
    done={}; t=0; order=[]; left=set(T)
    while left:
        t+=1
        ready=[u for u in left if all(p in done and done[p]+(0 if (p,u) in anti else T[p]['cost'])<=t for p in pred[u])]
        ready.sort(key=lambda u:(-T[u]['prio'],W[u],key[u]))
        slots=2; mem=1; alu=2; md=1
        for u in ready:
            if slots==0: break
            un=T[u]['unit']
            if un=='memory':
                if not mem: continue
                mem-=1
            elif un=='alu':
                if not alu: continue
                alu-=1
            elif un.startswith('r5900imul'):
                if not md: continue
                md-=1
            slots-=1; done[u]=t; order.append(u); left.discard(u)
    return order
# base key: reg weight then LUID approx (uid)
spec=importlib.util.spec_from_file_location('x','x')
base={u:u for u in T}
o=run(base); print('BASE'," ".join(map(str,o)))
res=[]
env=dict(os.environ,BLK="(code_label 242 ",BLKNO="4")
def check(o):
    r=subprocess.run([sys.executable,'srch.py',lreg,'257','END',tgt],env=dict(env,ORDER=' '.join(map(str,o[1:]))),capture_output=True,text=True)
    return r.stdout
print(check(o))
import itertools
if os.environ.get('PT'):
    best=[]
    for u in T:
        for dlt in (-2,-1,1,2):
            T[u]['prio']+=dlt; o=run(base)
            out=check(o); sc=int(re.search(r'ORDER score (\d+)',out).group(1)) if o[0]==257 else -1
            best.append((sc,u,dlt)); T[u]['prio']-=dlt
    best.sort(reverse=True); print(best[:15]); sys.exit()
random.seed(1); seen=set()
for it in range(N):
    key={u:random.random() for u in T}
    o=run(key)
    if o[0]!=257 or tuple(o) in seen: continue
    seen.add(tuple(o))
    out=check(o); sc=int(re.search(r'ORDER score (\d+)',out).group(1))
    res.append((sc,o))
res.sort(key=lambda x:-x[0])
for sc,o in res[:5]: print(sc,' '.join(map(str,o)))
