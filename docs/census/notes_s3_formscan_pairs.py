"""guest: pairs.py TPL BASE a,b J : exhaustive over regions a,b from BASE; print score<=8"""
import sys,re,json,itertools,g,shutil
from concurrent.futures import ThreadPoolExecutor
tpl,base,ab,J=sys.argv[1],json.loads(sys.argv[2]),[int(x) for x in sys.argv[3].split(',')],int(sys.argv[4])
T=open(tpl).read(); P=re.split(r'//@\{\n(.*?)\n//@\}\n',T,flags=re.S); F=[p.split(' ||| ') for p in P[1::2]]
def mk(c): return P[0]+''.join(F[k][c[k]]+'\n'+P[2*k+2] for k in range(len(F)))
L=[]
for pk in itertools.product(*[range(len(F[k])) for k in ab]):
    c=list(base)
    for k,v in zip(ab,pk): c[k]=v
    L.append(c)
def f(c):
    n='p'+'_'.join(map(str,c)); r=g.one((n,mk(c))); shutil.rmtree(g.W/n,ignore_errors=True); return r[0],r[1],c
with ThreadPoolExecutor(J) as ex: res=sorted(ex.map(f,L),key=str)
res.sort(key=lambda r:r[0])
for r in res:
    if r[0]<=8 or (r[1]==1 and r[0]<28): print(*r)
