# srch.py LREG FIRST_UID LAST_UID TARGET(r:h,...) [iters] [seed]
# hill-climb/anneal over dependency-legal reorders of insns strictly between call uid FIRST and LAST,
# using the ls2 local-alloc model, to reach TARGET allocation.
import sys,re,os,math,random
txt=open(sys.argv[1]).read()
i=txt.index(__import__('os').environ.get('BLK','(note 2 ')); j=txt.index(';; End of basic block',i)
blk=txt[i:j]
refs={};cross={};gr=set()
for m in re.finditer(r'^Register (\d+) used (\d+) times across \d+ insns in block '+__import__('os').environ.get('BLKNO','0')+r'(.*)$',txt,re.M):
    r=int(m.group(1)); refs[r]=int(m.group(2)); rest=m.group(3)
    c=re.search(r'crosses (\d+) call',rest); cross[r]=int(c.group(1)) if c else 0
    if re.search(r'; GR_REGS or none',rest): gr.add(r)
R=r'\(reg[/\w]*:\w+ (\d+)(?: \w+)?\)'
raw=[x for x in re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)[/\w]* )',blk) if re.match(r'\((insn|jump_insn|call_insn)',x)]
def parse(it):
    uid=int(re.match(r'\(\w+[/\w]* (\d+)',it).group(1))
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    d={'uid':uid,'txt':it}
    d['dead']=[int(x) for x in re.findall(r'REG_DEAD '+R,notes)]
    d['unused']=[int(x) for x in re.findall(r'REG_UNUSED '+R,notes)]
    d['sets']=[int(x) for x in re.findall(r'\(set '+R,pat)]
    d['clob']=[int(x) for x in re.findall(r'\(clobber '+R,pat)]
    ms=re.search(r'\(set '+R+r'\s*\((?:plus|mult|minus|and|ior|xor|ashift|lshiftrt|ashiftrt|truncate|subreg|sign_extend|zero_extend):\w+ (?:\((?:plus|minus):\w+ )?(?:\(subreg:\w+ )?'+R+r'(?: \d+\))?\s*(?:\(subreg:\w+ )?(?:'+R+r')?',pat)
    ms2=re.search(r'\(set '+R+r'\s*(?:\(subreg:\w+ )?'+R,pat)
    d['ops']=[int(x) for x in ms.groups()[1:] if x] if ms else ([int(ms2.group(2))] if ms2 else [])
    d['copy']=bool(ms2 and not ms)
    d['multi']=len(re.findall(r'\(set ',pat))>1
    hdr=pat.split('(insn_list',1)
    d['deps']=[int(x) for x in re.findall(r'\(insn_list(?::REG_DEP_\w+)? (\d+)',it)]
    return d
I=[parse(x) for x in raw]
names='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9'.split()
def sim(I):
    n=0; qty={}; Q=[]; hl={h:0 for h in ((4,5,6,7,8) if os.environ.get('BLKNO','0')=='0' else ())}; hr=[]
    def newq(r,b):
        q={'regs':[r],'birth':b,'death':None,'refs':refs.get(r,0),'id':len(Q),'cross':cross.get(r,0),'sugg':[]}; Q.append(q); qty[r]=q
    for d in I:
        n+=1; tied=None; sets=d['sets']; dead=d['dead']
        if sets:
            d0=sets[0]
            for r in d['ops']:
                if r in dead:
                    if r>=80 and r in qty and d0 in refs and d0 not in qty and d0>=80:
                        q=qty[r]; q['regs'].append(d0); q['refs']+=refs[d0]; q['cross']+=cross.get(d0,0); qty[d0]=q; q['death']=None; tied=r
                    elif r>=80 and r in qty and d0<80 and d['copy']:
                        qty[r]['sugg'].append(d0)
                    if r>=80 and r not in qty and r not in refs: continue
                    break
        for r in dead:
            if r==tied: continue
            if r>=80 and r in qty: qty[r]['death']=2*n+(1 if d['multi'] else 0)
            elif r<80 and r in hl: hr.append((r,hl.pop(r),2*n))
        for r in sets:
            if r>=80 and r in refs and r not in qty:
                newq(r,2*n)
                if d['copy'] and d['ops'] and d['ops'][0]<80 and d['ops'][0] in dead: qty[r]['sugg'].append(d['ops'][0])
            elif r<80 and r not in hl: hl[r]=2*n
        for r in d['clob']:
            if r>=80 and r in refs and r not in qty: newq(r,2*n-1)
        for r in d['unused']:
            if r>=80 and r in qty: qty[r]['death']=2*n+1
            elif r<80 and r in hl: hr.append((r,hl.pop(r),2*n+1))
    total=n
    for r,b in hl.items(): hr.append((r,b,2*total+1))
    for q in Q:
        if q['death'] is None: q['death']=2*total+1
    def pri(q):
        r=q['refs']; return int(((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth']))*10000)
    live={}
    for r,b,dd in hr:
        for k in range(b,dd): live.setdefault(k,set()).add(r)
    G=[q for q in Q if any(r in gr for r in q['regs'])]
    def free(reg,b,dd): return all(reg not in live.get(k,()) for k in range(b,dd))
    def regs_for(q): return [r for r in range(2,26) if not (q['cross'] and not 16<=r<=23)]
    def assign(q,c):
        fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
        for (b,dd) in ((fb,fd),(q['birth'],q['death'])):
            for reg in c:
                if free(reg,b,dd):
                    for k in range(b,dd): live.setdefault(k,set()).add(reg)
                    return reg
        return None
    for q in sorted([q for q in G if q['sugg']],key=lambda q:(-pri(q),q['id'])):
        c=[r for r in q['sugg'] if r in regs_for(q)]
        q['hard']=assign(q,c) if c else None
    for q in sorted(G,key=lambda q:(-pri(q),q['id'])):
        if q.get('hard') is None: q['hard']=assign(q,regs_for(q))
    if os.environ.get('PQ'):
        for q in sorted(G,key=lambda q:(-pri(q),q['id'])):
            if q['birth']>=80: print('   %-22s b%-3d d%-3d refs%-3d pri%-6d -> %s'%(q['regs'],q['birth'],q['death'],q['refs'],pri(q),names[q['hard']] if q['hard'] is not None else None))
    return {r:q['hard'] for q in G for r in q['regs']}
tgt={int(a):int(b) for a,b in (x.split(':') for x in sys.argv[4].split(','))}
def score(I): res=sim(I); return sum(res.get(r)==h for r,h in tgt.items()), res
uids=[d['uid'] for d in I]
lo=uids.index(int(sys.argv[2]))+1; hi=len(uids) if sys.argv[3]=="END" else uids.index(int(sys.argv[3]))
def legal(order):
    pos={d['uid']:k for k,d in enumerate(order)}
    for k,d in enumerate(order):
        for p in d['deps']:
            if p in pos and pos[p]>k: return False
    return True
assert legal(I)
if os.environ.get('ORDER'):
    want=[int(x) for x in os.environ['ORDER'].split()]
    by={d['uid']:d for d in I}
    assert sorted(want)==sorted(uids[lo:hi]), (set(want)^set(uids[lo:hi]))
    o=I[:lo]+[by[u] for u in want]+I[hi:]
    print('legal',legal(o))
    pos=pos_of=None
    sc,res=score(o); print('ORDER score',sc,'/',len(tgt))
    for r,h in sorted(tgt.items()):
        if res.get(r)!=h: print('  miss',r,'want',names[h],'got',names[res[r]] if res.get(r) is not None else None)
    if os.environ.get('V'):
        pl={d['uid']:k for k,d in enumerate(o)}
        for d in o[lo:hi]:
            bad=[p for p in d['deps'] if p in pl and pl[p]>pl[d['uid']]]
            if bad: print('  dep viol',d['uid'],'needs after',bad)
    sys.exit()
s0,res=score(I); print('start',s0,'/',len(tgt));
iters=int(sys.argv[5]) if len(sys.argv)>5 else 20000
random.seed(int(sys.argv[6]) if len(sys.argv)>6 else 1)
cur=list(I); cs=s0; best=(cs,list(cur)); T=1.0
pos_of=lambda o:{d['uid']:k for k,d in enumerate(o)}
for it in range(iters):
    a=random.randrange(lo,hi); b=random.randrange(lo,hi)
    if a==b: continue
    o=list(cur); x=o.pop(a); o.insert(b,x)
    # legality local check
    pos=pos_of(o); ok=True
    for k in range(min(a,b),max(a,b)+1):
        for p in o[k]['deps']:
            if p in pos and pos[p]>k: ok=False;break
        if not ok: break
    if not ok: continue
    sc,_=score(o)
    if sc>=cs or random.random()<math.exp((sc-cs)/T):
        cur,cs=o,sc
        if sc>best[0]:
            best=(sc,list(o)); print('it',it,'best',sc,flush=True)
            if sc==len(tgt): break
    T=max(0.05,1.0*(1-it/iters))
sc,o=best; res=sim(o)
open('best_%s.txt'%(sys.argv[6] if len(sys.argv)>6 else '1'),'w').write(' '.join(str(d['uid']) for d in o[lo:hi]))
print('BEST',sc,'/',len(tgt))
for r,h in sorted(tgt.items()):
    if res.get(r)!=h: print('  miss',r,'want',names[h],'got',names[res[r]] if res.get(r) is not None else None)
base=[d['uid'] for d in I]
print('ORDER',' '.join(str(d['uid']) for d in o[lo:hi]))
print('BASE ',' '.join(str(u) for u in base[lo:hi]))
