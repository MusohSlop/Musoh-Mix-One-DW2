"""vclimb.py UNIT TEMPLATE SEED ROUNDS [BATCH]: random climb over statement order AND per-statement alternative forms.
TEMPLATE is a full source with regions `//@{` .. `//@}`; each line of a region is one movable item; alternatives are
separated by ` ||| ` (an empty alternative drops the item; one alternative may hold several statements). Order rule: for a
local `name` assigned by `name = ` in the region, an item using it must follow an item assigning it.
Work dir is TEMPLATE + .d<SEED>; best source is saved as TEMPLATE + .best<SEED>.c. Closed MKNJ_SetCharaName (128 -> 0).
Review the winner's semantics by eye."""
import random,subprocess,re,os,shutil,sys
unit,tpl,seed,rounds=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4])
K=int(sys.argv[5]) if len(sys.argv)>5 else 40
random.seed(seed)
T=open(tpl).read(); ext='.cpp' if tpl.endswith('.cpp') else '.c'
parts=re.split(r'^[ \t]*//@\{\s*\n(.*?)^[ \t]*//@\}[ \t]*\n',T,flags=re.S|re.M)
fixed=parts[0::2]; regs=[[ [a.strip() for a in l.strip().split('|||')] for l in r.splitlines() if l.strip()] for r in parts[1::2]]
def asg(s): return set(re.findall(r'(?<![\w.>\]])(\w+) (?:[-+*/|&]|<<|>>)?= ',s))
allv=[set().union(*[asg(a) for it in r for a in it]) if r else set() for r in regs]
def ok(st):
    for ri,(r,g) in enumerate(zip(regs,st)):
        seen=set(); present=set().union(*[asg(r[i][a]) for i,a in g]) if g else set()
        for i,a in g:
            s=r[i][a]
            for v in re.findall(r'\w+',re.sub(r'(?:->|\.)\w+','',s)):
                if v in allv[ri] and v in present and v not in seen:
                    m=re.search(r'(?<![\w.>\]])%s = '%v,s)
                    f=re.search(r'\b%s\b'%v,s)
                    if not(m and m.start()<=f.start()): return False
            seen|=asg(s)
    return True
def src(st):
    o=fixed[0]
    for r,g,f in zip(regs,st,fixed[1:]):
        o+=''.join('    '+r[i][a]+'\n' for i,a in g if r[i][a])+f
    return o
def mut(st):
    st=[list(g) for g in st]
    for _ in range(random.choice([1,1,2,3,4])):
        g=random.choice([g for g in st if g]); ri=[x is g for x in st].index(True)
        if random.random()<.6:
            n=1 if random.random()<.7 else random.randint(1,3)
            i=random.randrange(len(g)); b=g[i:i+n]; del g[i:i+n]; j=random.randrange(len(g)+1); g[j:j]=b
        else:
            c=[k for k,(i,a) in enumerate(g) if len(regs[ri][i])>1]
            if c:
                k=random.choice(c); i,a=g[k]; g[k]=(i,random.randrange(len(regs[ri][i])))
    return st
def key(st): return src(st)
d=os.path.abspath(tpl+'.d%d'%seed)
def score(sts):
    shutil.rmtree(d,ignore_errors=True); os.makedirs(d)
    for i,s in enumerate(sts): open(f'{d}/s{seed}v{i:02d}{ext}','w',newline='\n').write(src(s))
    p=subprocess.run([sys.executable,'-B',os.path.join(os.path.dirname(os.path.abspath(__file__)),'tb.py'),unit,d],capture_output=True,text=True)
    r={int(a):int(b) for a,b in re.findall(r'^s\d+v(\d+) score (\d+)',p.stdout,re.M)}
    if not r: print('no scores:',p.stdout[-300:],p.stderr[-300:])
    return r
base=[[(i,0) for i in range(len(r))] for r in regs]
pool=[(base,score([base]).get(0,9999))]; seen={key(base)}
print('base',pool[0][1],'ok' if ok(base) else 'ORDER?',flush=True)
for R in range(rounds):
    c=[];t=0
    while len(c)<K and t<4000:
        t+=1; m=mut(random.choice(pool[:random.choice([2,6,24])])[0])
        if ok(m) and key(m) not in seen: seen.add(key(m)); c.append(m)
    old=pool[0][1]
    for i,v in score(c).items(): pool.append((c[i],v))
    pool.sort(key=lambda p:p[1]); pool=pool[:24]
    if pool[0][1]<old: open(tpl+'.best%d%s'%(seed,ext),'w',newline='\n').write(src(pool[0][0])); print(R,pool[0][1],flush=True)
    if pool[0][1]==0: break
print('end',[p[1] for p in pool[:8]])
