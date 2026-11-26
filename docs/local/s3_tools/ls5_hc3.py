# hc3.py LREG LABEL WANT LO HI ITERS SEED : hill-climb sched1 orders in insn window [LO,HI] (block insn numbers);
# score = WANT misses + a2-conflict-with-x(97) + 0.01*other changed regs; deps = reg true/anti/output + mem rules
import sys,re,io,contextlib,random
base,label=sys.argv[1],sys.argv[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
LO,HI,IT=int(sys.argv[4]),int(sys.argv[5]),int(sys.argv[6]); random.seed(int(sys.argv[7]))
XR=97; XH=6; HCF='hc%s.lreg'%sys.argv[7]
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
real={int(a):int(b) for a,b in re.findall(r'^;; Register (\d+) in (\d+)\.',t,re.M)}
RR=r'\(reg(?:/\w)*:\w+ (\d+)'
def info(it):
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]
    sets=set(int(x) for x in re.findall(r'\((?:set|clobber) '+RR,pat))
    sets|=set(int(x) for x in re.findall(r'\(set \(subreg(?:/\w)*:\w+ '+RR,pat))
    uses=set(int(x) for x in re.findall(RR,pat))-sets
    st=re.search(r'\(set \(mem',pat) is not None
    mem='(mem' in pat; vol='(mem/v' in pat; trap='trap_if' in pat
    off=re.search(r'\(set \(mem/s:(\w+) \(plus:SI '+RR+r'\) \(const_int (\d+)',pat)
    return dict(sets=sets,uses=uses,st=st,mem=mem,vol=vol,trap=trap,off=off.groups() if off else None)
ins=[(k,it) for k,it in enumerate(items) if it.startswith(('(insn','(jump','(call'))]
I={k:info(it) for k,it in ins}
def dep(a,b):
    A,B=I[a],I[b]
    if A['sets']&(B['uses']|B['sets']) or B['sets']&A['uses']: return True
    if A['trap'] and (B['mem'] or B['trap']) or B['trap'] and (A['st'] or A['trap']): return True
    if A['vol'] and B['vol']: return True
    if A['st'] and B['st']: return A['off'] is None or B['off'] is None or A['off']==B['off']
    if (A['st'] and B['mem'] and not B['st']) or (B['st'] and A['mem'] and not A['st']):
        return False   # struct stores vs scalar/stack loads assumed disjoint (fixed_scalar_and_varying_struct_p)
    return False
code=compile(open('sim3.py').read(),'sim3','exec')
win=[k for n,(k,it) in enumerate(ins,1) if LO<=n<=HI]
pre=[k for k,_ in enumerate(items) if k<win[0]]; post=[k for k,_ in enumerate(items) if k>win[-1]]
def run(order):
    import fixd
    its=[items[k] for k in pre]+fixd.fix([items[k] for k in order])+[items[k] for k in post]
    open(HCF,'w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim3.py',HCF,label]
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue(); d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    # qty ranges in a2
    rng=[(int(b),int(e)) for regs,b,e,h in re.findall(r'^(\[[^\]]*\])\s+b(\d+)\s+d(\d+).*?-> (\w+)',o,re.M) if h=='a2']
    # x lives
    pos={}; n=len([1 for k in pre if items[k].startswith(('(insn','(jump','(call','(code_label'))])
    xl=[]; cur=None
    for k in order:
        if items[k].startswith(('(insn','(jump','(call','(code_label')): n+=1
        if k not in I: continue
        if XR in I[k]['sets']: cur=2*n
        elif XR in I[k]['uses'] and cur is not None: xl.append((cur,2*n)); cur=None
    conf=sum(1 for b,e in rng for xb,xe in xl if b<xe and xb<e)
    miss=sum(1 for r,h in want.items() if d.get(r)!=h)
    oth=sum(1 for r,h in d.items() if r not in want and real.get(r)!=h)
    return miss+conf+0.01*oth, miss, conf, oth
def legal_moves(order,p):
    k=order[p]; lo=p; hi=p
    while lo>0 and not dep(order[lo-1],k): lo-=1
    while hi<len(order)-1 and not dep(k,order[hi+1]): hi+=1
    return lo,hi
order=list(win); best=run(order); print('start',best)
cur=best; bo=list(order)
for it in range(IT):
    o=list(order); p=random.randrange(len(o)); lo,hi=legal_moves(o,p)
    if lo==hi: continue
    q=random.randint(lo,hi); k=o.pop(p); o.insert(q,k)
    s=run(o)
    if s[0]<=cur[0] or random.random()<0.02:
        order=o; cur=s
        if s[0]<best[0]: best=s; bo=list(o); print(it,'best',s,flush=True)
    if best[1]==0 and best[2]==0 and best[3]==0: break
def uid(k): return re.match(r'\(\w+(?:/\w+)* (\d+)',items[k]).group(1)
print('final',best); print('order',' '.join(uid(k) for k in bo))
print('orig ',' '.join(uid(k) for k in win))
