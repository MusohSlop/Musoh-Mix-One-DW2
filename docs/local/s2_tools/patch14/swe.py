import json, os, subprocess, sys, tempfile
from pathlib import Path
REPO = Path('/home/dw2/wt/s2'); TC = REPO/'tools/ee-gcc'
H='/home/dw2/dw2-cache/s2/hE/'
FAM = {'2.9-ee-990721','2.9-ee-990721-divnop','2.9-ee-990721-olddor','2.9-ee-990721-divnop-olddor'}
def opt(l,k,d=None): return l[l.index(k)+1] if k in l else d
out=open(H+'swe.jsonl','a'); done=set()
for l in open(H+'swe.jsonl'): done.add(json.loads(l)['unit'])
work=Path(tempfile.mkdtemp(prefix='sw_',dir='/home/dw2/dw2-cache/s2/tmp'))
n=0
for uj in sorted(REPO.glob('src/**/*.unit.json')):
    meta=json.loads(uj.read_text()); comp=meta['compile']
    cv=opt(comp,'--compiler-version','2.9-ee-991111')
    if cv not in FAM: continue
    if opt(comp,'--language','c')!='c': continue
    base=Path(str(uj)[:-len('.unit.json')]); u=str(base.relative_to(REPO))
    if u in done: continue
    G=opt(comp,'--small-data','0')
    flags=[x.split('=',1)[1] for x in comp if x.startswith('--flag=')]+[comp[i+1] for i,x in enumerate(comp) if x=='--flag']
    ii=work/'x.i'
    r=subprocess.run(['cpp','-P','-undef','-nostdinc','-I',str(REPO/'include'),'-I',str(uj.parent),str(base.with_suffix('.c')),'-o',str(ii)],capture_output=True)
    if r.returncode: out.write(json.dumps({'unit':u,'err':'cpp'})+'\n'); continue
    env=dict(os.environ,DW2_EQDEAD='1')
    r=subprocess.run([str(TC/'qemu-i386'),H+'cc1_e','-quiet','-O2','-G',G,*flags,str(ii),'-o',str(work/'x.s')],capture_output=True,encoding='utf-8',errors='replace',env=env)
    ev=[l for l in r.stderr.splitlines() if l.startswith('EQ ')]
    out.write(json.dumps({'unit':u,'cv':cv,'state':meta.get('state'),'tier':meta.get('tier'),'rc':r.returncode,'ev':ev})+'\n'); out.flush(); n+=1
print('done',n)
