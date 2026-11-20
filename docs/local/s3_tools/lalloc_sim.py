# crude local-alloc simulator for one block of a lreg dump
import sys,re,os
SUM=int(os.environ.get('SUM','1'))
txt=open(sys.argv[1]).read()
label=sys.argv[2]  # e.g. "(code_label 1964 "
i=txt.index(label); j=txt.index(';; End of basic block',i)
blk=txt[i:j]
refs={int(a):int(b) for a,b in re.findall(r'^Register (\d+) used (\d+) times across \d+ insns in block',txt,re.M)}
cls={int(a):c for a,c in re.findall(r'^Register (\d+) used .*?in block.*?bytes; (.*?)\.?$',txt,re.M)}
# split insns
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier) )',blk)
n=0; qty={}; Q=[]  # qty: dict birth,death,refs,regs
def newq(r,b):
    q={'regs':[r],'birth':b,'death':None,'refs':refs.get(r,0),'id':len(Q)}; Q.append(q); qty[r]=q
order=[]
for it in items:
    if it.startswith('(note') or it.startswith('(code_label'): continue
    n+=1
    m=re.match(r'\((\w+) (\d+)',it); uid=m.group(2)
    pat_end=it.find('(expr_list:REG_'); 
    pat=it if pat_end<0 else it[:pat_end]
    notes='' if pat_end<0 else it[pat_end:]
    dead=[int(x) for x in re.findall(r'REG_DEAD \(reg[/\w]*:\w+ (\d+)\)',notes)]
    unused=[int(x) for x in re.findall(r'REG_UNUSED \(reg[/\w]*:\w+ (\d+)\)',notes)]
    sets=[int(x) for x in re.findall(r'\(set \(reg[/\w]*:\w+ (\d+)\)',pat)]
    clob=[int(x) for x in re.findall(r'\(clobber \(reg[/\w]*:\w+ (\d+)\)',pat)]
    # uses: regs in pattern minus sets
    allr=[int(x) for x in re.findall(r'\(reg[/\w]*:\w+ (\d+)\)',pat)]
    src_ops=[]
    ms=re.search(r'\(set \(reg[/\w]*:\w+ (\d+)\)\s*\((plus|mult|div|ashift|minus|and|ior|xor):\w+ \(reg[/\w]*:\w+ (\d+)\)\s*\(reg[/\w]*:\w+ (\d+)\)',pat)
    if ms: src_ops=[int(ms.group(3)),int(ms.group(4))]
    else:
        ms=re.search(r'\(set \(reg[/\w]*:\w+ (\d+)\)\s*\((ashift|lshiftrt|ashiftrt|plus|subreg):\w+ \(reg[/\w]*:\w+ (\d+)\)',pat)
        if ms: src_ops=[int(ms.group(3))]
        ms2=re.search(r'\(set \(reg[/\w]*:\w+ (\d+)\)\s*\(reg[/\w]*:\w+ (\d+)\)\)',pat)
        if ms2: src_ops=[int(ms2.group(2))]
    # deaths
    multi = len(re.findall(r'\(set ',pat))>1 and int(os.environ.get('MULTI','1'))
    for r in dead:
        if r in qty and r in refs: qty[r]['death']=2*n+(1 if multi else 0)
    tied=False
    if sets and sets[0] in refs and sets[0] not in qty:
        for r in src_ops:
            if r in dead and r in qty and qty[r]['death'] in (2*n,2*n+1) and r in refs:
                q=qty[r]; q['regs'].append(sets[0]); q['refs']+=refs[sets[0]] if SUM else 0; qty[sets[0]]=q; q['death']=None; tied=True; break
    for r in sets:
        if r in refs and r not in qty: newq(r,2*n)
    for r in clob:
        if r in refs and r not in qty: newq(r,2*n-1)
    for r in unused:
        if r in qty: qty[r]['death']=2*n+1
total=n
for q in Q:
    if q['death'] is None: q['death']=2*total+1
import math
def pri(q):
    r=q['refs']; 
    return int((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth'])*10000)
names='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9'.split()
alloc_order=list(range(2,16))+[24,25]
live={}
Qs=sorted(Q,key=lambda q:(-pri(q),q['id']))
gr=[q for q in Qs if any(cls.get(r,'').startswith('GR_REGS or none') or cls.get(r,'').startswith('LO01_AND_GR_REGS or none') for r in q['regs'])]
def free(reg,b,d):
    return all(reg not in live.get(k,()) for k in range(b,d))
for q in gr:
    fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
    if not int(os.environ.get('FAKE','1')): fb,fd=q['birth'],q['death']
    got=None; rb,rd=fb,fd
    for reg in alloc_order:
        if free(reg,fb,fd): got=reg;break
    if got is None:
        rb,rd=q['birth'],q['death']
        for reg in alloc_order:
            if free(reg,q['birth'],q['death']): got=reg;break
    q['hard']=got
    for k in range(rb,rd): live.setdefault(k,set()).add(got)
    print('%-20s b%-3d d%-3d refs%-3d pri%-6d -> %s'%(q['regs'],q['birth'],q['death'],q['refs'],pri(q),names[got] if got is not None else None))

if len(sys.argv)>3:
    t=open(sys.argv[3]).read(); i=t.index(';; Register dispositions:'); j=t.index(chr(10)*2,i)
    d=dict(re.findall(r'(\d+) in (\d+)',t[i:j])); bad=0
    for q in gr:
        for r in q['regs']:
            if int(d.get(str(r),-1))!=q['hard']: bad+=1; print('  mismatch',r,'real',names[int(d[str(r)])] if str(r) in d and int(d[str(r)])<26 else d.get(str(r)),'sim',names[q['hard']] if q['hard'] is not None else None)
    print('bad',bad)
