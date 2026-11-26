# minset.py LREG LABEL WANT < hits : greedy-minimise each 'OK bad 5 moves' line (moves applied as adjacent swaps in order)
import sys,re,io,contextlib,collections
base,label=sys.argv[1],sys.argv[2]
want=dict((int(a),int(b)) for a,b in (x.split(':') for x in sys.argv[3].split(',')))
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
def uid(it):
    m=re.match(r'\((?:insn|jump_insn|call_insn)(?:/[a-z]+)* (\d+)',it); return m.group(1) if m else None
code=compile(open(r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools\lalloc_sim2.py').read(),'sim2','exec')
def run(its):
    open('ms.lreg','w').write(t[:i]+'\n'.join(its)+t[j:])
    f=io.StringIO(); sys.argv=['sim2.py','ms.lreg',label,'q']
    with contextlib.redirect_stdout(f): exec(code,{'__name__':'x'})
    o=f.getvalue(); d=dict((int(a),int(b)) for a,b in re.findall(r'^D (\d+) (-?\d+)',o,re.M))
    return all(d.get(r)==h for r,h in want.items()) and int(re.search(r'bad (\d+)',o).group(1))<=5
def mv(its,a,b):
    its=list(its); ia=[k for k,x in enumerate(its) if uid(x)==a][0]; x=its.pop(ia)
    ib=[k for k,y in enumerate(its) if uid(y)==b][0]; its.insert(ib,x); return its
def app(ms):
    its=items
    for m in ms: a,b=m.split('<'); its=mv(its,a,b)
    return its
C=collections.Counter()
for line in sys.stdin:
    ms=line.split()[3:]
    k=0
    while k<len(ms):
        tr=ms[:k]+ms[k+1:]
        if run(app(tr)): ms=tr
        else: k+=1
    C[' '.join(sorted(ms))]+=1
for k,v in C.most_common(): print(v,k)
