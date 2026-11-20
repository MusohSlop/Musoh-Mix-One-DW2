import itertools,subprocess,os,collections
names={'T':328,'PY':323,'TY':326,'C':317,'X1':330,'ANG':318,'X2':331}
res=collections.defaultdict(list)
for p in itertools.permutations(names):
    q={x:i for i,x in enumerate(p)}
    if not (q['X1']>q['PY'] and q['X1']>q['TY'] and q['ANG']>q['C'] and q['X2']>q['X1'] and q['X2']>q['T']): continue
    order='308 311 '+' '.join(str(names[x]) for x in p)+' 336 342 343 344'
    out=subprocess.run(['python','fsim.py','v3.lreg','(code_label 304 '],env=dict(os.environ,ORDER=order,QUIET='1'),capture_output=True,text=True).stdout
    a=out.split('ALLOC')[1].strip()
    res[a].append(' '.join(p))
for a,v in res.items():
    tag=' <== TARGET' if all(x in a.split() for x in ['159=f0','160=f0','161=f2','162=f1','167=f0']) else ''
    print(a,len(v),tag)
    if tag:
        for x in v: print('    ',x)
