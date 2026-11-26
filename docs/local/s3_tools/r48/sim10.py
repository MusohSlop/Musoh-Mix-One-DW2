import sys, copy; sys.path.insert(0,'/home/dw2/dw2-cache/s3/r48'); import s2p as X
TGT=[int(x) for x in "274 284 337 347 277 341 296 343 281 286 282 298 289 310 364 320 326 294 368 345 369 300 371 301 330 314 324 349 303 331 315 350 317 333 352".split()]
X.TGT=TGT
M0=X.load(sys.argv[1],sys.argv[2])
for u in [u for u in M0['T'] if M0['T'][u]['unit']=='none']:
    del M0['T'][u]; M0['chain'].remove(u)
def barrier(M, k):
    pre=set(TGT[:k]); x=TGT[k]
    M['chain']=[u for u in M['chain'] if u in pre]+[x]+[u for u in M['chain'] if u not in pre and u!=x]
    for a in pre:
        if x not in M['T'][a]['succ']: M['T'][a]['succ'].append(x); M['kind'][(a,x)]='A'
    for b in M['T']:
        if b not in pre and b!=x and b not in M['T'][x]['succ']:
            M['T'][x]['succ'].append(b); M['kind'][(x,b)]='A'
M=copy.deepcopy(M0); barrier(M,23); o,c,P=X.sim(M); p=X.pref(o); print(p,'got',o[p:],'want',TGT[p:]); print(c)
res=[]
for k2 in range(24,len(TGT)):
    M=copy.deepcopy(M0); barrier(M,23); barrier(M,k2); o,c,P=X.sim(M); res.append((X.pref(o),k2))
for k1 in range(1,23):
    M=copy.deepcopy(M0); barrier(M,k1); barrier(M,23); o,c,P=X.sim(M); res.append((X.pref(o),k1,23))
res.sort(reverse=True); print(res[:8])
def chain(M, seq, k='O'):
    for a,b in zip(seq,seq[1:]):
        if b not in M['T'][a]['succ']: M['T'][a]['succ'].append(b); M['kind'][(a,b)]=k
for name,seq in (('full',[371,303,317,333,352]),('post',[303,317,333,352]),('p2',[303,317]),('p3',[303,317,333])):
    M=copy.deepcopy(M0); barrier(M,23); chain(M,seq); o,c,P=X.sim(M); print(name, X.pref(o))
    M=copy.deepcopy(M0); chain(M,seq); o,c,P=X.sim(M); print(name,'nobar', X.pref(o))
print('---')
for seq in ([303,317],[303,333],[303,352],[],[303,317,333],[303,317,352]):
    M=copy.deepcopy(M0); barrier(M,23); chain(M,seq)
    ch=M['chain']; i=ch.index(301); ch.remove(303); ch.insert(i+1,303)
    o,c,P=X.sim(M); p=X.pref(o); print(seq, p, o[p:p+4])
