# local-alloc simulator v2 (helperYY): adds hard-reg lives, call crossing, copy suggestions.
# usage: sim2.py LREG LABEL [quiet]   compares against ";; Register N in R." lines of LREG itself
import sys,re,os,math
txt=open(sys.argv[1]).read(); label=sys.argv[2]; quiet=len(sys.argv)>3
i=txt.index(label); j=txt.index(';; End of basic block',i); blk=txt[i:j]
refs={int(a):int(b) for a,b in re.findall(r'^Register (\d+) used (\d+) times across \d+ insns in block',txt,re.M)}
cls={int(a):c for a,c in re.findall(r'^Register (\d+) used .*?in block.*?bytes; (.*?)\.?$',txt,re.M)}
crs={int(a):c for a,c in re.findall(r'^Register (\d+) used (.*)$',txt,re.M)}
real={int(a):int(b) for a,b in re.findall(r'^;; Register (\d+) in (\d+)\.',txt,re.M)}
m=re.search(r';; Start of basic block \d+, registers live:([^\n]*)',txt[:i][::-1][::-1][txt[:i].rfind(';; Start of basic block'):] or '')
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',blk)
R=r'\(reg(?:/\w)*:\w+ (\d+)(?: \w+)?\)'
CALLUSED=set(range(1,16))|{24,25,31}
n=0; qty={}; Q=[]; hard={}  # hard[r]=[birth,death] list
hl=[]; calls=[]
def newq(r,b):
    q={'regs':[r],'birth':b,'death':None,'refs':refs.get(r,0),'id':len(Q),'sugg':[],'calls':0}; Q.append(q); qty[r]=q
hopen={}
for it in items:
    if it.startswith('(note') or it.startswith('(code_label'): continue
    n+=1
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    k=notes.find('(expr_list (use')
    if k>=0: notes=notes[:k]
    dead=[int(x) for x in re.findall(r'REG_DEAD '+R,notes)]
    unused=[int(x) for x in re.findall(r'REG_UNUSED '+R,notes)]
    sets=[int(x) for x in re.findall(r'\(set '+R,pat)]
    clob=[int(x) for x in re.findall(r'\(clobber '+R,pat)]
    allr=[int(x) for x in re.findall(R,pat)]
    iscall=it.startswith('(call_insn')
    if iscall: calls.append(2*n)
    # hard reg uses before set: live from start
    for r in allr:
        if r<32 and r not in sets and r not in hopen and not any(h[0]==r for h in hl): hopen[r]=0
    src_ops=[]
    ms=re.search(r'\(set '+R+r'\s*\((plus|mult|div|ashift|minus|and|ior|xor|lo_sum):\w+ '+R+r'\s*'+R,pat)
    if ms: src_ops=[int(ms.group(3)),int(ms.group(4))] if ms.group(2)!='lo_sum' or os.environ.get('LOTIE','1')=='1' else []
    else:
        ms=re.search(r'\(set '+R+r'\s*\((ashift|lshiftrt|ashiftrt|plus|lo_sum|subreg|zero_extend|sign_extend|neg|not):\w+ '+R,pat)
        if ms: src_ops=[int(ms.group(3))]
        ms2=re.search(r'\(set '+R+r'\s*'+R+r'\)',pat)
        if ms2: src_ops=[int(ms2.group(2))]
    multi=len(re.findall(r'\(set ',pat))>1
    for r in dead:
        if r in qty and r in refs: qty[r]['death']=2*n+(1 if multi else 0)
        if r<32 and r in hopen: hl.append((r,hopen.pop(r),2*n))
    # suggestions
    if ms2 if 'ms2' in dir() else False: pass
    mcp=re.match(r'\(insn(?:/[a-z]+)* \d+ \d+ \d+ \(set '+R+r'\s*'+R+r'\)\)',it)
    tied=False
    if sets and sets[0] in refs and sets[0] not in qty:
        for r in src_ops:
            if r in dead and r in qty and qty[r]['death'] in (2*n,2*n+1) and r in refs:
                q=qty[r]; q['regs'].append(sets[0]); q['refs']+=refs[sets[0]]; qty[sets[0]]=q; q['death']=None; tied=True; break
    for r in sets:
        if r in refs and r not in qty: newq(r,2*n)
        if r<32:
            if r in hopen: hl.append((r,hopen.pop(r),2*n))
            hopen[r]=2*n
    for r in clob:
        if r in refs and r not in qty: newq(r,2*n-1)
    if mcp:
        d,s=int(mcp.group(1)),int(mcp.group(2))
        if d in qty and s<32 and s in dead: qty[d]['sugg'].append(s)
        if d<32 and s in qty and s in dead: qty[s]['sugg'].append(d)
    for r in unused:
        if r in qty: qty[r]['death']=2*n+1
        if r<32 and r in hopen: hl.append((r,hopen.pop(r),2*n+1))
total=n
if os.environ.get("DBG"): print(sorted(hl)); print(calls)
for r,b in hopen.items(): hl.append((r,b,2*total+2))
for q in Q:
    if q['death'] is None: q['death']=2*total+1
    q['calls']=sum(1 for c in calls if q['birth']<c<q['death']) or any('crosses' in crs.get(r,'') for r in q['regs'])
def pri(q):
    r=q['refs']; return int((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth'])*10000)
names='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9'.split()
order=list(range(2,16))+[24,25]+list(range(16,24))
live={}
for r,b,d in hl:
    for k in range(b,d): live.setdefault(k,set()).add(r)
gr=[q for q in Q if any(cls.get(r,'').startswith(('GR_REGS or none','LO01_AND_GR_REGS or none')) for r in q['regs'])]
def free(reg,b,d): return all(reg not in live.get(k,()) for k in range(b,d))
def alloc(q,regs):
    fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
    for (b,d) in ((fb,fd),(q['birth'],q['death'])):
        for reg in regs:
            if q['calls'] and reg in CALLUSED: continue
            if free(reg,b,d):
                for k in range(b,d): live.setdefault(k,set()).add(reg)
                return reg
    return None
for q in sorted([q for q in gr if q['sugg']],key=lambda q:(-pri(q),q['id'])):
    q['hard']=alloc(q,q['sugg'])
for q in sorted(gr,key=lambda q:(-pri(q),q['id'])):
    if q.get('hard') is None: q['hard']=alloc(q,order)
bad=0
for q in sorted(gr,key=lambda q:(-pri(q),q['id'])):
    mm=[r for r in q['regs'] if real.get(r,-1)!=(q['hard'] if q['hard'] is not None else -1)]
    bad+=len(mm)
    if not quiet: print('%-20s b%-3d d%-3d refs%-3d pri%-6d -> %-4s %s'%(q['regs'],q['birth'],q['death'],q['refs'],pri(q),names[q['hard']] if q['hard'] is not None else None,
          ('MISMATCH real '+','.join(str(real.get(r)) for r in mm)) if mm else ''))
print('bad',bad)
for q in gr:
    for r in q['regs']: print('D',r,q['hard'] if q['hard'] is not None else -1)
