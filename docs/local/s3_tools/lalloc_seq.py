# seq.py LREG LABEL WANT "u1 u2 u3 ..." : rearrange the listed insns into exactly this order (in the slots they occupy)
import sys,re,io,contextlib
A=list(sys.argv); base,label=A[1],A[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in A[3].split(',')))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
code=compile(open(__file__.replace('seq.py','sim2.py')).read(),'sim2','exec')
for s in A[4:]:
    seq=s.split(); idx=[k for k,x in enumerate(items) if uid(x) in seq]
    byu={uid(items[k]):items[k] for k in idx}; its=list(items)
    for k,u in zip(idx,seq): its[k]=byu[u]
    open('bt.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim2.py','bt.lreg',label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue(); d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    print(all(d.get(r)==h for r,h in want.items()), re.search(r'bad \d+',o).group(0), s)
