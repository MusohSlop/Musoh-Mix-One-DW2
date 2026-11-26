"""pcl.py SEED SECONDS START: packet-header climb for AddStripSpr. Genome = token list interpreted with a symbolic pkt cursor."""
import random,subprocess,re,os,sys,time,copy
from concurrent.futures import ThreadPoolExecutor
seed,secs,start=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
random.seed(seed); W='/home/dw2/dw2-cache/s2/r110/p%d'%seed; os.makedirs(W,exist_ok=True)
U='src/game_cpp/098_feffect/AddStripSpr__9CEffect2DPUiUi'
S=open('/home/dw2/wt/s2/'+U+'.cpp').read()
a=S.index('*pkt++ = DmaCnt'); b=S.index('        j = 0;\n'); c=b+len('        j = 0;\n')
PRE,POST=S[:a],S[c:]
PRE=PRE.replace('struct GifTag {','union Word { unsigned int u; float f; };\nunion Tag { u64 d; unsigned int u[2]; };\nstruct GifTag {',1)
V={0:'DmaCnt | StripQwords',1:'0',2:'VifFlusha',3:'VifDirect | StripQwords',4:'StripTag',6:'StripRegisters'}
A32=['u','i','v','n','s']; A64=['u','s','g','n','l']
def lhs32(p,k,al):
    e='%s[%d]'%(p,k) if k else '*'+p
    if al=='u': return e
    t={'i':'int','v':'void *','n':'Word','s':'unsigned long'}[al]
    if al=='s': t='short *'
    x='((%s *)%s)[%d]'%(t,p,k)
    return x+'.u' if al=='n' else x
def cast32(al,v):
    return '(void *)(%s)'%v if al=='v' else '(short *)(%s)'%v if al=='s' else v
def lhs64(p,k,al):
    q='(%s + %d)'%(p,k) if k else p
    return {'u':'*(u64 *)%s','s':'*(long long *)%s','n':'((Tag *)%s)->d','l':'*(unsigned long *)%s','g':'*(u64 *)%s'}[al]%q
def gen(g):
    out=[];cur=0;saved=set();p=None;val={};done=set();used=set();jd=False
    decl={'direct':'unsigned int *direct;','p':'u64 *p;','u1':'unsigned int u1;','u2':'unsigned int u2;','q1':'u64 q1;','q2':'u64 q2;'}
    for t in g['t']:
        k=t[0]
        if k=='adv':
            n=min(t[1],8-cur)
            if n>0:
                out.append('pkt += %d;'%n if n>1 else 'pkt++;'); cur+=n
        elif k=='sv':
            o=(3 if t[1]=='direct' else 4)-cur
            if t[1]=='direct':
                if t[2] and o==0: out.append('direct = pkt++;'); cur+=1
                else: out.append('direct = pkt + %d;'%o if o else 'direct = pkt;')
            else:
                out.append('p = (u64 *)(pkt + %d);'%o if o else 'p = (u64 *)pkt;'); p=4
            saved.add(t[1]); used.add(t[1])
        elif k=='pk':
            if p is not None:
                n=(8-p)//2; out.append('pkt = (unsigned int *)(p + %d);'%n if n else 'pkt = (unsigned int *)p;'); cur=8
        elif k=='set':
            v,w=t[1],t[2]
            if len(t)>3 and t[3] and w in (0,3):
                out.append('%s = %s;'%(v,V[w].split(' | ')[0])); out.append('%s |= StripQwords;'%v)
            else: out.append('%s = %s;'%(v,V[w]))
            val[v]=w; used.add(v)
        elif k=='j': out.append('j = 0;'); jd=True
        elif k=='st':
            w,post,al,uv=t[1:5]
            if w in done: continue
            done.add(w)
            vs=[x for x in val if val[x]==w]
            v=vs[-1] if (uv and vs) else V[w]
            if w==3 and 'direct' in saved and t[5]: out.append('%s = %s;'%(lhs32('direct',0,al),cast32(al,v)))
            elif w<4:
                if post and cur==w:
                    if al=='u': out.append('*pkt++ = %s;'%v)
                    else: out.append('%s = %s; pkt++;'%(lhs32('pkt',0,al),cast32(al,v)))
                    cur+=1
                else: out.append('%s = %s;'%(lhs32('pkt',w-cur,al),cast32(al,v)))
            else:
                if p is not None and t[5]:
                    if post and p==w: out.append('*p++ = %s;'%v); p+=2
                    else: out.append('p[%d] = %s;'%((w-p)//2,v))
                elif post and cur==w:
                    out.append('%s = %s; pkt += 2;'%(lhs64('pkt',0,al),v)); cur+=2
                elif al=='g': out.append('((GifTag *)(pkt + %d))->%s = %s;'%(4-cur,'control' if w==4 else 'registers',v))
                else: out.append('%s = %s;'%(lhs64('pkt',w-cur,al),v))
    for w in V:
        if w not in done:
            if w<4: out.append('pkt[%d] = %s;'%(w-cur,V[w]))
            else: out.append('*(u64 *)(pkt + %d) = %s;'%(w-cur,V[w]))
    if cur<8: out.append('pkt += %d;'%(8-cur))
    if not jd: out.append('j = 0;')
    loop=[decl[x] for x in decl if x in used and not g['f'].get(x)]; fn=[decl[x] for x in decl if x in used and g['f'].get(x)]
    pr=PRE.replace('    unsigned int z;\n','    unsigned int z;\n'+''.join('    '+x+'\n' for x in fn),1)
    return pr+'\n'.join(loop+out)+'\n'+POST
def T(*x): return list(x)
B={}
tail=[T('j')]
B['base']={'t':[T('st',0,1,'u',0,0),T('set','u1',1),T('st',1,1,'u',1,0),T('st',2,1,'u',0,0),T('sv','direct',1),T('set','u1',3),T('st',4,0,'u',0,0),T('st',3,0,'u',1,1),T('st',6,0,'u',0,0),T('adv',4)]+tail,'f':{}}
B['b30']={'t':[T('st',0,1,'u',0,0),T('st',1,1,'v',0,0),T('st',2,1,'u',0,0),T('sv','direct',1),T('st',4,0,'u',0,0),T('st',6,0,'u',0,0),T('adv',4),T('st',3,0,'u',0,1)]+tail,'f':{}}
B['b59']={'t':[T('st',0,1,'u',0,0),T('st',1,1,'u',0,0),T('st',2,1,'u',0,0),T('set','u1',3,1),T('sv','direct',1),T('st',4,0,'u',0,0),T('st',6,0,'u',0,0),T('adv',4),T('st',3,0,'u',1,1)]+tail,'f':{}}
def mut(g):
    g=copy.deepcopy(g); t=g['t']
    for _ in range(random.choice([1,1,1,2,2,3,4])):
        r=random.random()
        if r<.40:
            i=random.randrange(len(t)); x=t.pop(i); t.insert(random.randrange(len(t)+1),x)
        elif r<.70:
            x=random.choice(t)
            if x[0]=='st':
                f=random.choice([2,3,4,5])
                if f==3: x[3]=random.choice(A32 if x[1]<4 else A64) if random.random()<.6 else 'u'
                else: x[f]^=1
            elif x[0]=='sv' and x[1]=='direct': x[2]^=1
            elif x[0]=='adv': x[1]=random.choice([1,2,3,4,4,8])
            elif x[0]=='set':
                if x[2] in (0,3): x[3:]=[random.randint(0,1)]
        elif r<.90:
            n=random.choice(['adv','set','set','sv','pk','svd'])
            x={'adv':T('adv',random.choice([1,2,4,4])),'set':random.choice([T('set',random.choice(['u1','u2']),random.choice([0,1,2,3]),random.randint(0,1)),T('set',random.choice(['q1','q2']),random.choice([4,6]))]),'sv':T('sv','p',0),'svd':T('sv','direct',random.randint(0,1)),'pk':T('pk')}[n]
            t.insert(random.randrange(len(t)+1),x)
            if n=='set':
                for y in t:
                    if y[0]=='st' and y[1]==x[2]: y[4]=1
            if n=='sv':
                for y in t:
                    if y[0]=='st' and y[1]>=4: y[5]=1
        elif r<.97:
            i=random.randrange(len(t))
            if t[i][0] in('adv','set','sv','pk'): t.pop(i)
        else:
            v=random.choice(['direct','p','u1','u2','q1','q2']); g['f'][v]=not g['f'].get(v)
    return g
def score(x):
    i,s=x; f='%s/c%d.cpp'%(W,i); open(f,'w').write(s)
    r=subprocess.run(['nice','python3','/home/dw2/dw2-cache/s2/t.py',U,'--src',f,'--quiet'],capture_output=True,text=True)
    m=re.search(r'score (\d+)',r.stdout); return int(m.group(1)) if m else 99999
seen={}; pool=[]
def run(gs):
    ss=[]
    for g in gs:
        s=gen(g)
        if s in seen: continue
        seen[s]=1; ss.append((g,s))
    with ThreadPoolExecutor(4) as ex: r=list(ex.map(score,[(i,s) for i,(g,s) in enumerate(ss)]))
    for (g,s),v in zip(ss,r): pool.append((v,len(g['t']),g,s))
    pool.sort(key=lambda p:(p[0],p[1])); del pool[40:]
run([B[x] for x in start.split(',')]); print('start',[p[0] for p in pool],flush=True)
t0=time.time(); best=pool[0][0]; n=0; hist={}
while time.time()-t0<secs:
    c=[mut(random.choice(pool[:random.choice([3,10,40])])[2]) for _ in range(16)]
    run(c); n+=16
    if pool[0][0]<best:
        best=pool[0][0]; open(W+'/best%d.cpp'%best,'w').write(pool[0][3]); print(int(time.time()-t0),n,best,flush=True)
    if best==0: break
print('end',n,[p[0] for p in pool[:10]])
for p in pool[:3]: print(p[2])
