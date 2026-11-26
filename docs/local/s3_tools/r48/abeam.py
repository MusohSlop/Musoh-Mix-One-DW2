import sys, itertools, copy; sys.path.insert(0,'/home/dw2/dw2-cache/s3/r48'); import s2p as X
TGT=[int(x) for x in "274 284 337 347 277 341 296 343 281 286 282 298 289 310 364 320 326 294 368 345 369 300 371 301 330 314 324 349 303 331 315 350 317 333 352".split()]
X.TGT=TGT; X.ALAT=1; pos_t={u:i for i,u in enumerate(TGT)}
M=X.load(sys.argv[1],sys.argv[2])
for u in [u for u in M['T'] if M['T'][u]['unit']=='none']:
    del M['T'][u]; M['chain'].remove(u)
def kt(o):
    p=[pos_t[x] for x in o if not str(x).startswith('P')]
    return sum(1 for i in range(len(p)) for j in range(i+1,len(p)) if p[i]>p[j])
slot = sys.argv[3]=='slot'
regs=[2,3,4,5,6,7,8,9,10,11,12,18]
n=len(M['chain']); cands=[]
for pos in range(n+1):
    for rs in [(r,) for r in regs]:
        for mode in ('rw','r'):
            for mem in (0,1):
                rd=set(rs); wr=set(rs) if mode=='rw' else set()
                cands.append((pos,rd,wr,mem))
    cands.append((pos,set(),set(),1))
def ins(base,a):
    L=sorted(base+[a],key=lambda x:x[0])
    return [(p+i,rd,wr,m) for i,(p,rd,wr,m) in enumerate(L)],L
o0=X.sim(M,[],slot)[0]
beam=[((kt(o0),-X.pref(o0)),[])]
print('start',beam[0][0]); sys.stdout.flush()
for depth in range(int(sys.argv[4])):
    nb=[]
    for sc,base in beam:
        for a in cands:
            b,L=ins(base,a)
            try: o=X.sim(M,b,slot)[0]
            except RecursionError: continue
            nb.append(((kt(o),-X.pref(o)),L,o))
    nb.sort(key=lambda x:x[0]); seen=set(); beam=[]
    for sc,L,o in nb:
        k=tuple(o)
        if k in seen: continue
        seen.add(k); beam.append((sc,L))
        if len(beam)==8: break
    print('depth',depth+1,beam[0][0],[(p,sorted(r),sorted(w),m) for p,r,w,m in beam[0][1]]); sys.stdout.flush()
    if beam[0][0][0]==0: break
print('chain',M['chain'])
