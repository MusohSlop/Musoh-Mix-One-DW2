# FP-capable local-alloc sim for one block of a GCC 2.95 .lreg dump
# usage: fsim.py LREG "(code_label N " [GREG]   env ORDER="uid uid ..." to reorder insns of the block
import sys,re,os,math
txt=open(sys.argv[1]).read()
label=sys.argv[2]
i=txt.index(label); j=txt.index(';; End of basic block',i)
blk=txt[i:j]
refs={int(a):int(b) for a,b in re.findall(r'^Register (\d+) used (\d+) times across \d+ insns in block',txt,re.M)}
cls={int(a):c for a,c in re.findall(r'^Register (\d+) used .*?in block.*?bytes; (.*?)\.?$',txt,re.M)}
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)[/\w]* )',blk)
insns=[]
for it in items:
    m=re.match(r'\((\w+)[/\w]* (\d+)',it)
    if not m: continue
    kind,uid=m.group(1),int(m.group(2))
    if kind=='note': continue
    insns.append((kind,uid,it))
if os.environ.get('ORDER'):
    order=[int(x) for x in os.environ['ORDER'].split()]
    byuid={u:(k,u,t) for k,u,t in insns}
    head=[x for x in insns if x[0]=='code_label']
    rest=[byuid[u] for u in order]
    assert len(head)+len(rest)==len(insns), (len(head),len(rest),len(insns))
    insns=head+rest
R=r'\(reg[/\w]*:\w+ (\d+)\)'
Q=[]; qty={}; n=0
def nm(r):
    return os.environ.get('N_%d'%r, str(r))
for kind,uid,it in insns:
    n+=1
    if kind=='code_label': continue
    pe=it.find('(expr_list:REG_')
    pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    dead=[int(x) for x in re.findall(r'REG_DEAD '+R,notes)]
    unused=[int(x) for x in re.findall(r'REG_UNUSED '+R,notes)]
    sets=[int(x) for x in re.findall(r'\(set '+R,pat)]
    clob=[int(x) for x in re.findall(r'\(clobber '+R,pat)]
    ops=[]
    ma=re.search(r'asm_operands',pat)
    if ma:
        mv=re.search(r'\("=\w+"\) 0\[(.*?)\]',pat,re.S)
        if mv: ops=[int(x) for x in re.findall(r'^\s*'+R+r'\s*$',mv.group(1),re.M)]
    else:
        ms=re.search(r'\(set '+R+r'\s*\((\w+):\w+ '+R+r'\s*'+R+r'\)',pat)
        if ms: ops=[int(ms.group(3)),int(ms.group(4))]
        else:
            ms=re.search(r'\(set '+R+r'\s*\((\w+):\w+ '+R,pat)
            if ms and ms.group(2)!='mem': ops=[int(ms.group(3))]
            ms2=re.search(r'\(set '+R+r'\s*'+R+r'\)',pat)
            if ms2: ops=[int(ms2.group(2))]
    combined=None
    if sets and sets[0] in refs and sets[0] not in qty:
        for r in ops:
            if r in dead and r in qty:
                q=qty[r]; q['regs'].append(sets[0]); q['refs']+=refs[sets[0]]; qty[sets[0]]=q; q['death']=None; combined=r; break
    for r in dead:
        if r in qty and r!=combined: qty[r]['death']=2*n
    for r in sets:
        if r in refs and r not in qty:
            q={'regs':[r],'birth':2*n,'death':None,'refs':refs[r],'id':len(Q)}; Q.append(q); qty[r]=q
    for r in clob:
        if r in refs and r not in qty:
            q={'regs':[r],'birth':2*n-1,'death':None,'refs':refs[r],'id':len(Q)}; Q.append(q); qty[r]=q
    for r in unused:
        if r in qty: qty[r]['death']=2*n+1
total=n
for q in Q:
    if q['death'] is None: q['death']=2*total+1
def pri(q):
    r=q['refs']
    return int((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth'])*10000)
want=os.environ.get('CLS','FP_REGS')
gr=[q for q in Q if any(cls.get(r,'').startswith(want) for r in q['regs'])]
gr.sort(key=lambda q:(-pri(q),q['id']))
live={}
def free(reg,b,d): return all(reg not in live.get(k,()) for k in range(b,d))
res={}
for q in gr:
    fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
    got=None; rb,rd=fb,fd
    for reg in range(32):
        if free(reg,fb,fd): got=reg;break
    if got is None:
        rb,rd=q['birth'],q['death']
        for reg in range(32):
            if free(reg,rb,rd): got=reg;break
    q['hard']=got
    for k in range(rb,rd): live.setdefault(k,set()).add(got)
    for r in q['regs']: res[r]=got
    if not os.environ.get('QUIET'):
        print('%-22s b%-3d d%-3d refs%-3d pri%-6d -> f%s'%([nm(r) for r in q['regs']],q['birth'],q['death'],q['refs'],pri(q),got))
if len(sys.argv)>3:
    t=open(sys.argv[3]).read(); a=t.index(';; Register dispositions:'); b=t.index('\n\n',a)
    d={int(x):int(y) for x,y in re.findall(r'(\d+) in (\d+)',t[a:b])}
    bad=[(r,d.get(r,-1)-32,res[r]) for r in res if d.get(r,-1)-32!=res[r]]
    print('bad',bad)
print('ALLOC',' '.join('%s=f%s'%(nm(r),res[r]) for r in sorted(res)))
