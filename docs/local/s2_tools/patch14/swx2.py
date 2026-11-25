import json, os, subprocess, sys, tempfile
from pathlib import Path
REPO = Path('/home/dw2/wt/s2'); TC = REPO/'tools/ee-gcc'
H='/home/dw2/dw2-cache/s2/hE/'
FAM = {'2.9-ee-990721','2.9-ee-990721-divnop','2.9-ee-990721-olddor','2.9-ee-990721-divnop-olddor'}
def opt(l,k,d=None): return l[l.index(k)+1] if k in l else d
out=open(H+'swx.jsonl','w')
work=Path(tempfile.mkdtemp(prefix='sw_',dir='/home/dw2/dw2-cache/s2/tmp'))
n=0
for uj in sorted(REPO.glob('src/**/*.unit.json')):
    meta=json.loads(uj.read_text()); comp=meta['compile']
    cv=opt(comp,'--compiler-version','2.9-ee-991111')
    if cv not in FAM or opt(comp,'--language','c')!='c++': continue
    base=Path(str(uj)[:-len('.unit.json')]); u=str(base.relative_to(REPO))
    G=opt(comp,'--small-data','0')
    flags=[x.split('=',1)[1] for x in comp if x.startswith('--flag=')]+[comp[i+1] for i,x in enumerate(comp) if x=='--flag']
    ii=work/'x.ii'
    subprocess.run(['cpp','-P','-undef','-nostdinc','-I',str(REPO/'include'),'-I',str(uj.parent),str(base.with_suffix('.cpp')),'-o',str(ii)],capture_output=True)
    asm=[];ev=[];rc=0
    for m in ('0','1'):
        env=dict(os.environ,DW2_EQDEAD=m)
        if m=='1': env['DW2_NO11']='1'
        r=subprocess.run([str(TC/'qemu-i386'),H+'cc1plus','-quiet','-O2','-G',G,*flags,str(ii),'-o',str(work/'x.s')],capture_output=True,encoding='utf-8',errors='replace',env=env)
        rc|=r.returncode; ev=[l for l in r.stderr.splitlines() if l.startswith('EQ ')]
        asm.append((work/'x.s').read_text(errors='replace') if (work/'x.s').exists() else '')
        if not ev: break
    out.write(json.dumps({'unit':u,'cv':cv,'state':meta.get('state'),'rc':rc,'ev':ev,'diff':len(asm)>1 and asm[0]!=asm[1]})+'\n'); out.flush(); n+=1
print('done',n)
