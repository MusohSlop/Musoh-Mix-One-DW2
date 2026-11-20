import math,itertools
def alloc(Q,total):
    # Q: list of (name, refs, birth, death) in birth order
    pri=lambda q:int(math.floor(math.log2(q[1]))*q[1]/(q[3]-q[2])*10000)
    order=sorted(range(len(Q)),key=lambda i:(-pri(Q[i]),i))
    live={}; res={}
    for i in order:
        nm,r,b,d=Q[i]
        fb=max(0,b-2+b%2); fd=min(total*2+1,d+2-d%2)
        got=None
        for rng in ((fb,fd),(b,d)):
            for reg in range(8):
                if all(reg not in live.get(k,()) for k in range(*rng)): got=reg;break
            if got is not None: break
        for k in range(*rng): live.setdefault(k,set()).add(got)
        res[nm]=got
    return res
def run(seq,struct):
    n={x:i+2 for i,x in enumerate(seq)}  # label=1
    B=lambda a:2*n[a]
    Q=struct(B)
    Q.sort(key=lambda q:q[2])
    return alloc(Q,len(seq)+2)
S={}
S['base']=lambda B:[('Q1',4,B('L'),B('ANG')),('C',2,B('C'),B('ANG')),('Q2',6,B('X1'),B('CMP')),('K',2,B('K'),B('CMP'))]
S['no300tie']=lambda B:[('L',2,B('L'),B('A')),('Q1',2,B('A'),B('ANG')),('C',2,B('C'),B('ANG')),('Q2',6,B('X1'),B('CMP')),('K',2,B('K'),B('CMP'))]
S['x1split']=lambda B:[('Q1',4,B('L'),B('ANG')),('C',2,B('C'),B('ANG')),('X1',2,B('X1'),B('X2')),('Q2',4,B('X2'),B('CMP')),('K',2,B('K'),B('CMP'))]
S['fosplit']=lambda B:[('Q1',4,B('L'),B('ANG')),('C',2,B('C'),B('ANG')),('X1',4,B('X1'),B('F')),('Q2',2,B('F'),B('CMP')),('K',2,B('K'),B('CMP'))]
S['Kglob']=lambda B:[('Q1',4,B('L'),B('ANG')),('C',2,B('C'),B('ANG')),('Q2',6,B('X1'),B('CMP'))]
S['Cglob']=lambda B:[('Q1',4,B('L'),B('ANG')),('Q2',6,B('X1'),B('CMP')),('K',2,B('K'),B('CMP'))]
S['Lglob']=lambda B:[('Q1',2,B('A'),B('ANG')),('C',2,B('C'),B('ANG')),('Q2',6,B('X1'),B('CMP')),('K',2,B('K'),B('CMP'))]
T={'Q1':0,'C':2,'Q2':1,'K':0}
cur='L A T PY TY C X1 ANG X2 F K CMP'.split()
for k,f in S.items():
    r=run(cur,f); print(k,r, 'TARGET' if all(r.get(a,v)==v for a,v in T.items()) else '')
print('--- refs variants')
for r1 in (2,3,4,5,6,7,8):
  for r2 in (3,4,5,6,7,8):
    for rc in (2,3):
      for rk in (2,3):
        f=lambda B:[('Q1',r1,B('L'),B('ANG')),('C',rc,B('C'),B('ANG')),('Q2',r2,B('X1'),B('CMP')),('K',rk,B('K'),B('CMP'))]
        r=run(cur,f)
        if all(r.get(a,v)==v for a,v in T.items()): print(r1,r2,rc,rk,r)
