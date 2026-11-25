"""guest: g.py TEMPLATE(list regions) SPEC.json : compile picks, print score, loop move count"""
import sys,re,json,subprocess,os
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
W=Path('/home/dw2/dw2-cache/s3/wfbd/g'); W.mkdir(exist_ok=True)
OD='/home/dw2/dw2-cache/full158/checkout/tools/mips-binutils/runtime/usr/bin/mipsel-linux-gnu-objdump'
env=dict(os.environ,LD_LIBRARY_PATH='/home/dw2/dw2-cache/full158/checkout/tools/mips-binutils/runtime/usr/lib/x86_64-linux-gnu')
R='/home/dw2/wt/s3'
def one(a):
    name,src=a
    d=W/name; d.mkdir(exist_ok=True); f=d/'WriteFrameBuffer.cpp'; f.write_text(src)
    o=d/'trial.o'
    c=subprocess.run(['nice','python3',R+'/tools/cc.py',str(f),'-o',str(o),'--small-data','8','--compiler-version','2.9-ee-990721','--assembler-version','2.9-ee-991111a','--language','c++','--flag=-fno-exceptions','-I',str(d)],capture_output=True,text=True,cwd=str(d))
    if c.returncode: return (99999,0,name,(c.stdout+c.stderr)[-200:])
    a=subprocess.run([OD,'-d',str(o)],capture_output=True,text=True,env=env).stdout
    # loop: the backward branch region; count register moves between lw 0(s1) .. bnez
    L=[l.split('\t')[2:] for l in a.splitlines() if re.match(r'\s+[0-9a-f]+:',l)]
    A=[l.split('\t') for l in a.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
    mv=0;sz=len(A)*4
    for x in A:
        ad=int(x[0].strip(' :'),16)
        if x[2].startswith('b') and len(x)>3:
            m=re.search(r'([0-9a-f]+) <',x[3])
            if m and int(m.group(1),16)<ad:
                lo=int(m.group(1),16)
                mv=sum(1 for y in A if lo<=int(y[0].strip(' :'),16)<=ad+4 and y[2]=='move' and 'zero' not in y[3])
    r=subprocess.run(['python3',R+'/tools/diff.py',str(o),'--symbol','WriteFrameBuffer__8CTexturePUiisss','--original-address','0x2f8b78','--relocate','--context','0'],capture_output=True,text=True,cwd=R)
    m=re.search(r'^score (\d+)',r.stdout,re.M)
    return (int(m.group(1)) if m else 99998,mv,name,'')
if __name__=='__main__':
    V=json.load(open(sys.argv[1])); J=int(sys.argv[2]) if len(sys.argv)>2 else 4
    with ThreadPoolExecutor(J) as ex: res=list(ex.map(one,V))
    for r in sorted(res): print(*r)
