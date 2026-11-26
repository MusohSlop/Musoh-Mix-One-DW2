"""mp.py BASE VARS [sort]: grid of replacement variants; score, size, and a block-5 map read per column (after 0x158)."""
import sys,subprocess,re,os
from concurrent.futures import ThreadPoolExecutor
U='src/game_c/044_kanji/KMakeSp'; D='/home/dw2/dw2-cache/s2/kj/g/'; os.makedirs(D,exist_ok=True)
BASE=open(sys.argv[1]).read(); ns={}; exec(open(sys.argv[2]).read(),ns); V=ns['V']
K=[('mh',r'11804\(s5\)'),('X',r'-26056\(gp\)'),('Y',r'-26052\(gp\)'),('mw',r'11800\(s5\)'),('lx',r'11808\(s5\)'),('R1',r'-26060\(gp\)'),
   ('kx',r'11820\(s5\)'),('ky',r'11824\(s5\)'),('cx',r'11756\(s5\)'),('ox',r'11780\(s5\)'),('oy',r'11784\(s5\)'),('cy',r'11760\(s5\)')]
INS=re.compile(r'^.?\s+([0-9a-f]+) [0-9a-f]{8} (\S+)\s+(\S+)')
def cols(out):
    S=[[],[]]
    for line in out.splitlines():
        for side,(a,b) in enumerate(((0,60),(60,120))):
            m=INS.match(line[a:b])
            if m: S[side].append((int(m.group(1),16),m.group(2),m.group(3)))
    return S
def regs(ins):
    d={}; seen={}
    for ad,op,o in ins:
        if ad<0x158 or ad>0x240: continue
        for k,pat in K:
            if op=='lw' and re.search(','+pat+'$',o):
                n=k
                if k=='R1' and 'R1' in d: n='R2'
                if n not in d: d[n]=o.split(',')[0]
        if op in('mult',) and 'P' not in d and len(d)>8: pass
    return d
NM=['mh','X','Y','mw','lx','R1','R2','kx','ky','cx','ox','oy','cy']
def order(ins):
    return [ (op,o.split(',')[-1]) for ad,op,o in ins if 0x198<=ad<0x1e0]
def one(it):
    n,reps=it; s=BASE
    for a,b in reps:
        if s.count(a)!=1: return n,'REPL %d: %s'%(s.count(a),a[:40])
        s=s.replace(a,b)
    f=D+n+'.c'; open(f,'w').write(s)
    r=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py',U,'--src',f,'--full'],capture_output=True,text=True,cwd='/home/dw2/wt/s2')
    sc=re.findall(r'score (\d+)',r.stdout); sz=re.findall(r'compiled size (\d+)',r.stdout)
    if not sc: return n,'ERR '+(r.stdout+r.stderr)[-150:].replace('\n',' ')
    o,c=cols(r.stdout); ro,rc=regs(o),regs(c)
    hit=sum(ro.get(k)==rc.get(k) for k in NM)
    return n,'%4s %s m%-2d %s'%(sc[0],sz[0] if sz else '?',hit,' '.join(k+'='+(rc.get(k,'-').upper() if rc.get(k)==ro.get(k) else rc.get(k,'-')) for k in NM))
items=list(V.items())
with ThreadPoolExecutor(5) as ex: res=list(ex.map(one,items))
if len(sys.argv)>3: res.sort(key=lambda x:(x[1][:4]))
for n,r in res: print('%-10s %s'%(n,r))

