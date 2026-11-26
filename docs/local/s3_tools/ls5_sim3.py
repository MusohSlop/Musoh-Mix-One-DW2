# sim3.py LREG LABEL [q] : GCC 2.95 local-alloc re-run for one block (fixes over lalloc_sim2: only regs with
# REG_BASIC_BLOCK==b and exactly one death are local; header/notes not counted as insns; ties per combine_regs
# operand order; suggested pass uses exact range; MULTI=1 env extends deaths in multi-set insns like sim2)
import sys,re,os,math
txt=open(sys.argv[1]).read(); label=sys.argv[2]; quiet=len(sys.argv)>3
i=txt.index(label); j=txt.index(';; End of basic block',i); blk=txt[i:j]
bm=re.search(r'basic block (\d+)',label); B=int(bm.group(1)) if bm else None
hdr={}
for m in re.finditer(r'^Register (\d+) used (\d+) times across (\d+) insns( in block (\d+))?;(.*)$',txt,re.M):
    r=int(m.group(1)); rest=m.group(6); d=re.search(r'dies in (\d+) places',rest)
    hdr[r]=dict(refs=int(m.group(2)),blk=int(m.group(5)) if m.group(5) else -1,deaths=int(d.group(1)) if d else 1,cls=([x for x in rest.strip().rstrip('.').split('; ') if 'REG' in x]+[''])[0])
real={int(a):int(b) for a,b in re.findall(r'^;; Register (\d+) in (\d+)\.',txt,re.M)}
if B is None: B=max(h['blk'] for h in hdr.values())
local={r for r,h in hdr.items() if h['blk']==B and h['deaths']==1}
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',blk)
R=r'\((?:reg|subreg)(?:/\w)*:\w+ \(?(?:reg(?:/\w)*:\w+ )?(\d+)'
RR=r'\(reg(?:/\w)*:\w+ (\d+)'
MULTI=os.environ.get('MULTI','0')=='1'
n=0; qty={}; Q=[]; hl=[]; hopen={}
def newq(r,b):
    q=dict(regs=[r],birth=b,death=-1,refs=hdr[r]['refs'],id=len(Q),sugg=[],csugg=[],cls=hdr[r]['cls']); Q.append(q); qty[r]=q
for r in (1,29,30): hopen[r]=0
for it in items:
    if not it.startswith(('(insn','(jump_insn','(call_insn','(code_label')): continue
    n+=1
    if it.startswith('(code_label'): continue
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    k=notes.find('(expr_list (use')
    if k>=0: notes=notes[:k]
    dead=[int(x) for x in re.findall(r'REG_DEAD '+RR,notes)]
    unused=[int(x) for x in re.findall(r'REG_UNUSED '+RR,notes)]
    sets=[int(x) for x in re.findall(r'\(set '+RR,pat)]
    clob=[int(x) for x in re.findall(r'\(clobber '+RR,pat)]
    allr=[int(x) for x in re.findall(RR,pat)]
    for r in allr:
        if r<64 and r not in sets and r not in hopen and r not in dead: pass
    nsets=len(re.findall(r'\(set ',pat)); single = nsets==1 or all(s in unused for s in sets[1:])
    # tie candidates
    cand=[]; copy=False
    m=re.search(r'\(set '+RR+r'\)\s*(.*)',pat,re.S)
    if m and sets and single:
        src=m.group(2).strip()
        mc=re.match(R+r'\)',src)
        if mc and (src.startswith('(reg') or src.startswith('(subreg')): cand=[int(mc.group(1))]; copy=True
        else:
            mo=re.match(r'\((plus|minus|mult|div|udiv|mod|ashift|ashiftrt|lshiftrt|and|ior|xor|neg|not|sign_extend|zero_extend|truncate|lo_sum|subreg):\w+ (.*)',src,re.S)
            if mo and mo.group(1)!='subreg':
                cand=[int(x) for x in re.findall(r'^\s*'+R,mo.group(2))]
                rest=re.sub(r'^\s*(\((?:reg|subreg)[^()]*(?:\([^()]*\))?[^()]*\))','',mo.group(2),count=1)
                m2=re.match(r'\s*'+R,rest)
                if m2: cand.append(int(m2.group(1)))
            elif src.startswith('(subreg'):
                ms=re.match(R,src)
                if ms: cand=[int(ms.group(1))]; copy=True
    s0=sets[0] if sets else None; combined=None
    for u in cand:
        if s0 is None: break
        if u<64 and s0 in local and s0 not in qty:   # hard ureg -> suggestion
            newq(s0,2*n); (qty[s0]['csugg'] if copy else qty[s0]['sugg']).append(u); continue
        if s0<64 and u in qty:
            (qty[u]['csugg'] if copy else qty[u]['sugg']).append(s0); continue
        if u in qty and u in dead and s0 in local and s0 not in qty and u!=s0:
            q=qty[u]; q['regs'].append(s0); q['refs']+=hdr[s0]['refs']; qty[s0]=q; combined=u; break
    for r in dead:
        if r==combined: continue
        if r in qty: qty[r]['death']=2*n+(1 if (MULTI and nsets>1) else 0)
        if r<64 and r in hopen: hl.append((r,hopen.pop(r),2*n))
    for r in sets:
        if r in local and r not in qty: newq(r,2*n)
        if r in qty: qty[r]['death']=-1
        if r<64: hopen[r]=2*n
    for r in clob:
        if r in local and r not in qty: newq(r,2*n-1)
    for r in unused:
        if r in qty: qty[r]['death']=2*n+1
        if r<64 and r in hopen: hl.append((r,hopen.pop(r),2*n+1))
total=n
for r,b in hopen.items(): hl.append((r,b,2*total+2))
for q in Q:
    if q['death']<0: q['death']=2*total+1
def pri(q):
    r=q['refs']; return int((math.floor(math.log2(r)) if r>0 else 0)*r/(q['death']-q['birth'])*10000)
names='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9'.split()
order=[int(x) for x in os.environ.get('ORDER','2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25').split(',')]
live={}
for r,b,d in hl:
    for k in range(b,d): live.setdefault(k,set()).add(r)
gr=[q for q in Q if q['cls'].startswith(('GR_REGS','LO01_AND_GR_REGS'))]
def free(reg,b,d): return all(reg not in live.get(k,()) for k in range(b,d))
def take(reg,b,d):
    for k in range(b,d): live.setdefault(k,set()).add(reg)
def ffr(q,regs,b,d):
    for reg in regs:
        if free(reg,b,d): take(reg,b,d); return reg
    return None
srt=sorted(gr,key=lambda q:(-pri(q),q['id']))
for q in srt:
    q['hard']=None
    if q['csugg'] or q['sugg']:
        q['hard']=ffr(q,[r for r in order if r in (q['csugg'] or q['sugg'])],q['birth'],q['death'])
        if q['hard'] is None and q['csugg'] and q['sugg']: q['hard']=ffr(q,[r for r in order if r in q['sugg']],q['birth'],q['death'])
for q in srt:
    if q['hard'] is None:
        fb=max(0,q['birth']-2+q['birth']%2); fd=min(total*2+1,q['death']+2-q['death']%2)
        q['hard']=ffr(q,order,fb,fd)
        if q['hard'] is None: q['hard']=ffr(q,order,q['birth'],q['death'])
bad=0
for q in srt:
    mm=[r for r in q['regs'] if real.get(r,-1)!=(q['hard'] if q['hard'] is not None else -1)]
    bad+=len(mm)
    if not quiet: print('%-16s b%-3d d%-3d refs%-3d pri%-6d -> %-4s %s'%(q['regs'],q['birth'],q['death'],q['refs'],pri(q),names[q['hard']] if q['hard'] is not None else None,('MISMATCH real '+','.join(names[real[r]] if r in real else 'None' for r in mm)) if mm else ''))
print('bad',bad)
for q in gr:
    for r in q['regs']: print('D',r,q['hard'] if q['hard'] is not None else -1)
