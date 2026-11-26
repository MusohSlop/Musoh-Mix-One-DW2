import sys,re,io,contextlib
base,label,HF=sys.argv[1],sys.argv[2],sys.argv[3]
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
by={uid(x):x for x in items if uid(x)}; pre=[x for x in items if not uid(x)]
code=compile(open(r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools\ls5_sim3.py').read(),'sim3','exec')
def show(order,tag):
    its=pre+[by[u] for u in order]
    open('ana.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['s','ana.lreg',label]
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    q=[l for l in f.getvalue().splitlines() if re.match(r'\[(128|163|129|166|168)',l) or re.match(r'\[\d+, (165|167)',l)]
    print(tag,' ; '.join(re.sub(r'\s+',' ',l)[:60] for l in q))
base_order=[uid(x) for x in items if uid(x)]
show(base_order,'BASE ')
pos={u:k for k,u in enumerate(base_order)}
for line in open(HF):
    o=line.split('|')[1].split()
    ch=[u for u in ('260','287','290','292','297','299','301','306','308','315','327','328','349','337') if o.index(u)!=pos[u]]
    print('pos', ' '.join(f'{u}:{pos[u]}>{o.index(u)}' for u in ('260','287','292','297','299','301','308','315','327','328','294')))
    show(o,'HIT  ')
