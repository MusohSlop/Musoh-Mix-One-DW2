# lsim2: local-alloc sim (whole block 0) derived from s3 lalloc_sim.py; adds DI class, s-regs, call-crossing, hard-reg lifetimes, copy suggestions
import sys,re,os,math
txt=open(sys.argv[1]).read()
i=txt.index(__import__('os').environ.get('BLK','(note 2 ')); j=txt.index(';; End of basic block',i)
blk=txt[i:j]
refs={};cross={};gr=set()
for m in re.finditer(r'^Register (\d+) used (\d+) times across \d+ insns in block '+__import__('os').environ.get('BLKNO','0')+r'(.*)$',txt,re.M):
    r=int(m.group(1)); refs[r]=int(m.group(2)); rest=m.group(3)
    c=re.search(r'crosses (\d+) call',rest); cross[r]=int(c.group(1)) if c else 0
    if re.search(r'; GR_REGS or none',rest): gr.add(r)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)[/\w]* )',blk)
n=0; qty={}; Q=[]
hl={}  # hard reg -> birth
hard_ranges=[]
if __import__('os').environ.get('BLKNO','0')=='0':
  for h in (4,5,6,7,8): hl[h]=0
R=r'\(reg[/\w]*:\w+ (\d+)(?: \w+)?\)'
def newq(r,b):
    q={'regs':[r],'birth':b,'death':None,'refs':refs.get(r,0),'id':len(Q),'cross':cross.get(r,0),'sugg':[]}; Q.append(q); qty[r]=q
for it in items:
    if not re.match(r'\((insn|jump_insn|call_insn)',it): continue
    n+=1
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    dead=[int(x) for x in re.findall(r'REG_DEAD '+R,notes)]
    unused=[int(x) for x in re.findall(r'REG_UNUSED '+R,notes)]
    sets=[int(x) for x in re.findall(r'\(set '+R,pat)]
    clob=[int(x) for x in re.findall(r'\(clobber '+R,pat)]
    src_ops=[]
    ms=re.search(r'\(set '+R+r'\s*\((?:plus|mult|minus|and|ior|xor|ashift|lshiftrt|ashiftrt|truncate|subreg|sign_extend|zero_extend):\w+ (?:\((?:plus|minus):\w+ )?(?:\(subreg:\w+ )?'+R+r'(?: \d+\))?\s*(?:\(subreg:\w+ )?(?:'+R+r')?',pat)
    if ms: src_ops=[int(x) for x in ms.groups()[1:] if x]
    ms2=re.search(r'\(set '+R+r'\s*(?:\(subreg:\w+ )?'+R,pat)
    if ms2 and not ms: src_ops=[int(ms2.group(2))]
    multi=len(re.findall(r'\(set ',pat))>1
    tied=None
    if len(sets)>=1:
        d0=sets[0]
        for r in src_ops:
            if r in dead:
                if r<80 and d0>=80 and d0 in refs and d0 not in qty:
                    pass  # hard->pseudo copy suggestion handled after birth
                elif r>=80 and r in qty and d0 in refs and d0 not in qty and d0>=80:
                    q=qty[r]; q['regs'].append(d0); q['refs']+=refs[d0]; q['cross']+=cross.get(d0,0); qty[d0]=q; q['death']=None; tied=r; break
                elif r>=80 and r in qty and d0<80 and not ms:
                    qty[r]['sugg'].append(d0)
                if r>=80 and r not in qty and r not in refs: continue
                break
    for r in dead:
        if r==tied: continue
        if r>=80 and r in qty: qty[r]['death']=2*n+(1 if multi else 0)
        elif r<80 and r in hl: hard_ranges.append((r,hl.pop(r),2*n))
    for r in sets:
        if r>=80 and r in refs and r not in qty:
            newq(r,2*n)
            if ms2 and not ms and int(ms2.group(2))<80 and int(ms2.group(2)) in dead: qty[r]['sugg'].append(int(ms2.group(2)))
        elif r<80 and r not in hl: hl[r]=2*n
    for r in clob:
        if r>=80 and r in refs and r not in qty: newq(r,2*n-1)
    for r in unused:
        if r>=80 and r in qty: qty[r]['death']=2*n+1
        elif r<80 and r in hl: hard_ranges.append((r,hl.pop(r),2*n+1))
total=n
for r,b in hl.items(): hard_ranges.append((r,b,2*total+1))
for q in Q:
    if q['death'] is None: q['death']=2*total+1
def pri(q):
    r=q['refs']; return int(((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth']))*10000)
names='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9'.split()
live={}
for r,b,d in hard_ranges:
    for k in range(b,d): live.setdefault(k,set()).add(r)
G=[q for q in Q if any(r in gr for r in q['regs'])]
order=list(range(2,26))
def free(reg,b,d): return all(reg not in live.get(k,()) for k in range(b,d))
def regs_for(q): return [r for r in order if not (q['cross'] and not 16<=r<=23)]
def assign(q,cands):
    fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
    for (b,d) in ((fb,fd),(q['birth'],q['death'])):
        for reg in cands:
            if free(reg,b,d):
                for k in range(b,d): live.setdefault(k,set()).add(reg)
                return reg
    return None
# pass 1: suggested
S=sorted([q for q in G if q['sugg']],key=lambda q:(-pri(q),q['id']))
for q in S:
    c=[r for r in q['sugg'] if r in regs_for(q)]
    q['hard']=assign(q,c) if c else None
for q in sorted(G,key=lambda q:(-pri(q),q['id'])):
    if q.get('hard') is None: q['hard']=assign(q,regs_for(q))
V=os.environ.get('V')
for q in sorted(G,key=lambda q:(-pri(q),q['id'])):
    if V: print('%-22s b%-3d d%-3d refs%-3d x%d pri%-6d -> %s'%(q['regs'],q['birth'],q['death'],q['refs'],q['cross'],pri(q),names[q['hard']] if q['hard'] is not None else None))
res={r:q['hard'] for q in G for r in q['regs']}
if len(sys.argv)>2 and sys.argv[2]!='-':
    t=open(sys.argv[2]).read(); i=t.index(';; Register dispositions:'); j=t.index('\n\n',i)
    d=dict(re.findall(r'(\d+) in (\d+)',t[i:j])); bad=0
    for r,h in sorted(res.items()):
        if int(d.get(str(r),-1))!=h: bad+=1; print('  mismatch',r,'real',d.get(str(r)),'sim',h)
    print('bad',bad)
if len(sys.argv)>3:
    for r in sys.argv[3].split(','): print(r, names[res[int(r)]] if res.get(int(r)) is not None else None, end='; ')
    print()
