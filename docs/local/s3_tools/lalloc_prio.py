# prio.py LREG LABEL : compute haifa priorities and reg weights for a block from LOG_LINKS in a post-sched1 dump
import sys,re,functools
t=open(sys.argv[1]).read(); label=sys.argv[2]
i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
R=r'\(reg(?:/\w)*:\w+ (\d+)(?: \w+)?\)'
ins={}; order=[]
for it in items:
    m=re.match(r'\((insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it)
    if not m: continue
    u=int(m.group(2)); s=re.sub(r'\s+',' ',it)
    pe=s.find('(insn_list'); ne=s.find('(expr_list:REG_')
    pat=s[:pe if pe>=0 else (ne if ne>=0 else len(s))]
    deps=[(k or '',int(d)) for k,d in re.findall(r'insn_list(?::(\w+))? (\d+)',s)]
    notes=s[ne:] if ne>=0 else ''
    k=notes.find('(expr_list (use'); notes=notes if k<0 else notes[:k]
    dead=len(set(re.findall(r'REG_DEAD '+R,notes)))
    sets=len(set(x for x in re.findall(r'\(set '+R,pat) if int(x)>=64))
    if re.search(r'\b(udiv|div|umod|mod):',pat): c=37
    elif re.search(r'\bmult:',pat): c=4
    elif re.search(r'\(set \(reg[^()]*\) \(mem',pat) or re.search(r'zero_extend:\w+ \(mem',pat): c=2
    elif m.group(1)=='call_insn': c=1
    else: c=1
    ins[u]={'c':c,'deps':deps,'w':sets-dead,'txt':pat[:90]}; order.append(u)
succ={u:[] for u in order}
for u in order:
    for k,d in ins[u]['deps']:
        if d in succ: succ[d].append((u,k))
@functools.lru_cache(None)
def pr(u):
    c=ins[u]['c']
    if not succ[u]: return c
    return max((0 if k else c)+pr(v) for v,k in succ[u])
want=[int(x) for x in sys.argv[3].split(',')] if len(sys.argv)>3 else order
for u in want: print(u,'prio',pr(u),'w',ins[u]['w'],ins[u]['txt'])
