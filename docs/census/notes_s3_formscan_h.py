"""guest: h.py TEMPLATE SEED N JOBS : random picks; print variants whose loop store offsets match the original and loop has 1 move"""
import sys,re,random,subprocess,os
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import g
tpl,seed,N,J=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
random.seed(seed)
T=open(tpl).read()
P=re.split(r'//@\{\n(.*?)\n//@\}\n',T,flags=re.S); F=[p.split(' ||| ') for p in P[1::2]]
W=Path(f'/home/dw2/dw2-cache/s3/wfbd/h{seed}'); W.mkdir(exist_ok=True)
TGT=sorted([-28,-24,-16,-12,4,0,0,0])
def one(n):
    c=[random.randrange(len(f)) for f in F]
    src=P[0]+''.join(F[k][c[k]]+'\n'+P[2*k+2] for k in range(len(F)))
    d=W/f'{n%64}_{os.getpid()}_{n}'; d.mkdir(exist_ok=True); f=d/'WriteFrameBuffer.cpp'; f.write_text(src); o=d/'trial.o'
    r=subprocess.run(['nice','python3',g.R+'/tools/cc.py',str(f),'-o',str(o),'--small-data','8','--compiler-version','2.9-ee-990721','--assembler-version','2.9-ee-991111a','--language','c++','--flag=-fno-exceptions','-I',str(d)],capture_output=True,text=True,cwd=str(d))
    if r.returncode: return None
    a=subprocess.run([g.OD,'-d',str(o)],capture_output=True,text=True,env=g.env).stdout
    A=[l.split('\t') for l in a.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
    subprocess.run(['rm','-rf',str(d)])
    best=None
    for x in A:
        ad=int(x[0].strip(' :'),16)
        if x[2].startswith('b') and len(x)>3:
            m=re.search(r'([0-9a-f]+) <',x[3])
            if m and int(m.group(1),16)<ad:
                lo=int(m.group(1),16)
                B=[y for y in A if lo<=int(y[0].strip(' :'),16)<=ad+4]
                st=[tuple(re.match(r'\w+,(-?\d+)\((\w+)\)',y[3]).groups()) for y in B if y[2]=='sw']
                mv=[y[3] for y in B if y[2]=='move' and 'zero' not in y[3]]
                best=(st,mv)
    if not best: return None
    st,mv=best
    off=sorted(int(a) for a,b in st)
    sc=sum(1 for a in set(TGT) if TGT.count(a)>0 and off.count(a)==TGT.count(a))
    import itertools
    mv=[m for m in mv if 's' not in m]
    o16=[b for a,b in st if a=='-16']; o12=[b for a,b in st if a=='-12']
    if off==TGT and o16 and set(o16)!=set(o12): return (len(A)*4,c,mv,' '.join(f'{a}({b})' for a,b in st))
with ThreadPoolExecutor(J) as ex:
    for r in ex.map(one,range(N)):
        if r: print(*r,flush=True)
