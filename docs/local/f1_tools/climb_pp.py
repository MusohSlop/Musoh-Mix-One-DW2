"""climb_pp.py: adjacent-swap hill climb over the camera block statement order of set_pc_pos (FR). Diagnostic."""
import subprocess, sys, re, itertools
s=open('v/pp0.c').read()
a=s[s.index(" r=((float)(csel_buff->count-9)"):s.index(" SetCameraPos(csel_buff->pos);")]
R='r'
M={'b0':" csel_buff->base[0]=0;\n",'b1':" csel_buff->base[1]=0;\n",'b3':" csel_buff->base[3]=1.0f;\n",'p1':" csel_buff->pos[1]=-260.0f;\n",
   'p0':" csel_buff->pos[0]=csel_buff->base[0];\n",'i0':" csel_buff->interest[0]=csel_buff->base[0];\n",'i2':" csel_buff->interest[2]=-%s;\n"%R,
   'b2':" csel_buff->base[2]=-%s;\n"%R,'p3':" csel_buff->pos[3]=1.0f;\n",'i1':" csel_buff->interest[1]=-100.0f;\n",'n':" n=sel;\n",
   'i3':" csel_buff->interest[3]=1.0f;\n",'p2':" csel_buff->pos[2]=-%s-710.0f;\n"%R,'r':" r=csel_buff->radius;\n"}
HEAD=" csel_buff->radius=((float)(csel_buff->count-9)*300.0f / 19.0f)+200.0f;\n i=0;\n"
def valid(o):
    return o.index('r')<min(o.index(k) for k in ('i2','b2','p2'))
def score(orders):
    names=[]
    for k,o in enumerate(orders):
        n='cl%d'%k; names.append(n)
        open('v/%s.c'%n,'w',newline='\n').write(s.replace(a,HEAD+''.join(M[x] for x in o)))
    out=subprocess.run(['bash','rs.sh','fr','set_pc_pos','0x298d98','src/game_c/054_charsel']+names,capture_output=True,text=True).stdout
    sc={}
    for l in out.splitlines():
        m=re.match(r'cl(\d+): score (\d+)',l)
        if m: sc[int(m.group(1))]=int(m.group(2))
    return [sc.get(k,9999) for k in range(len(orders))]
cur=sys.argv[1].split(); best=score([cur])[0]; print(best,' '.join(cur),flush=True)
seen={tuple(cur)}
for rnd in range(int(sys.argv[2]) if len(sys.argv)>2 else 6):
    cand=[]
    for i in range(len(cur)):
        for j in range(i+1,len(cur)):
            o=cur[:]; x=o.pop(i); o.insert(j,x)
            if valid(o) and tuple(o) not in seen: cand.append(o); seen.add(tuple(o))
            o=cur[:]; x=o.pop(j); o.insert(i,x)
            if valid(o) and tuple(o) not in seen: cand.append(o); seen.add(tuple(o))
    sc=score(cand)
    k=min(range(len(cand)),key=lambda t:sc[t])
    print('round',rnd,'best',sc[k],' '.join(cand[k]),flush=True)
    if sc[k]>=best: break
    best=sc[k]; cur=cand[k]
    if best==0: break
