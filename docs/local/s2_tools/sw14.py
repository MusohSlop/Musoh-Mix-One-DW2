"""sw14.py OUT: every 990721-family unit under its own variant (divnop-olddor / olddor: pinned vs A vs B) and every other family
unit under divnop-olddor pinned vs A vs B. One TSV row each."""
import json, subprocess, sys, tempfile
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
REPO=Path('/home/dw2/wt/s2'); TC=REPO/'tools/ee-gcc'; VAR=REPO/'tools/ee-gcc-variants'; P='/home/dw2/dw2-cache/s2/p14/'
def opt(l,k,d=None): return l[l.index(k)+1] if k in l else d
def run(exe,args):
    return subprocess.run([str(TC/'qemu-i386'),str(exe)]+args,capture_output=True,encoding='utf-8',errors='replace')
def clean(p): return [l for l in Path(p).read_text(errors='replace').splitlines() if not l.lstrip().startswith(('.file','.ident'))]
top=Path(tempfile.mkdtemp(prefix='sw14_',dir='/home/dw2/dw2-cache/s2/tmp'))
def one(uj):
    meta=json.loads(uj.read_text()); comp=meta['compile']; cv=opt(comp,'--compiler-version','2.9-ee-991111')
    if not cv.startswith('2.9-ee-990721'): return
    lang=opt(comp,'--language','c'); G=opt(comp,'--small-data','0')
    flags=[x.split('=',1)[1] for x in comp if x.startswith('--flag=')]+[comp[i+1] for i,x in enumerate(comp) if x=='--flag']
    base=Path(str(uj)[:-len('.unit.json')]); src=base.with_suffix('.cpp' if lang=='c++' else '.c')
    w=Path(tempfile.mkdtemp(dir=top)); ii=w/('x.ii' if lang=='c++' else 'x.i')
    if subprocess.run(['cpp','-P','-undef','-nostdinc','-I',str(REPO/'include'),'-I',str(uj.parent),str(src),'-o',str(ii)],capture_output=True).returncode: return (base,meta,cv,lang,'cppfail','')
    fe='cc1plus' if lang=='c++' else 'cc1'
    use='2.9-ee-990721-olddor' if cv=='2.9-ee-990721-olddor' else '2.9-ee-990721-divnop-olddor'
    k='od5' if cv=='2.9-ee-990721-olddor' else 'od5d'
    old=VAR/('ee-gcc'+use.replace('2.9-ee-','2.9-'))/'lib/gcc-lib/ee/2.9-ee-990721'/fe
    res=[]
    rs=[run(old,['-quiet','-O2','-G',G,*flags,str(ii),'-o',str(w/'o.s')])]
    for r in 'AB': rs.append(run(P+r+k+'/'+fe,['-quiet','-O2','-G',G,*flags,str(ii),'-o',str(w/(r+'.s'))]))
    if any(x.returncode for x in rs): return (base,meta,cv,lang,'fail%s'%[x.returncode for x in rs],'')
    o=clean(w/'o.s')
    return (base,meta,cv,lang,'same' if o==clean(w/'A.s') else 'DIFF','same' if o==clean(w/'B.s') else 'DIFF')
with ThreadPoolExecutor(10) as ex, open(sys.argv[1],'w') as fo:
    for x in ex.map(one,sorted(REPO.glob('src/**/*.unit.json'))):
        if x: fo.write('\t'.join([str(x[0].relative_to(REPO)),str(x[1].get('state')),x[2],x[3],x[4],x[5]])+'\n')
