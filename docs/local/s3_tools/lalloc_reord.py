import sys,re
src,dst,label=sys.argv[1],sys.argv[2],sys.argv[3]
moves=sys.argv[4:]  # "A<B" : move insn uid A to just before uid B
t=open(src).read()
i=t.index(label); j=t.index(';; End of basic block',i)
blk=t[i:j]
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',blk)
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
for mv in moves:
    a,b=mv.split('<')
    ia=[k for k,it in enumerate(items) if uid(it)==a][0]
    x=items.pop(ia)
    ib=[k for k,it in enumerate(items) if uid(it)==b][0]
    items.insert(ib,x)
open(dst,'w').write(t[:i]+'\n'.join(items)+t[j:])
