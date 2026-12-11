#!/usr/bin/env python3
"""Root consistency test (PROCESS.md 3, volatile route B): does every exact unit that references SYMBOLS still MATCH when those
globals are declared volatile?  usage: volatile_test.py SYM [SYM...]"""
import json,os,re,subprocess,sys,tempfile,glob
from pathlib import Path
M=Path(__file__).resolve().parents[1];orig=M/'inputs/extracted/SLPM_620.05';syms=sys.argv[1:]
env=dict(os.environ,DW2_EE_TOOLCHAIN=str(M/'tools/ee-gcc'))
out=Path(tempfile.mkdtemp(prefix='vt_',dir=str(M/'build')))
pat=re.compile(r'\b('+'|'.join(map(re.escape,syms))+r')\b')
def qualify(text):
    # split each tested symbol out of declaration lists into its own volatile declaration
    decl=re.compile(r'(?P<ext>extern\s+)?(?P<ty>(?:unsigned\s+|signed\s+)?(?:int|short|float|char|long|u8|u16|u32|u64|s8|s16|s32|s64|u_int|u_long|u_short|u_char))\s+(?P<list>[^;{}()=]*?);')
    def fix(m):
        if re.search(r'volatile\s+$',m.string[max(0,m.start()-16):m.start()]):return m.group(0)
        items=[x.strip() for x in m.group('list').split(',')]
        hit=[x for x in items if x in syms]
        if not hit or 'volatile' in m.group(0):return m.group(0)
        rest=[x for x in items if x not in syms]
        ext=m.group('ext') or ''
        s=(ext+m.group('ty')+' '+','.join(rest)+';') if rest else ''
        return s+''.join('%svolatile %s %s;'%(ext,m.group('ty'),x) for x in hit)
    return decl.sub(fix,text)
units=[]
U=json.load(open(M/'config/units.json'))
for u in U['units']:
    src=M/U['worktrees']/('slot-'+u['slot'])/u['source']
    b=u['check'].get('bindings');bp=(M/U['worktrees']/('slot-'+b['slot'])/b['path']) if b else None
    units.append(('legacy',src,M,u['compile_args'],u['check_args'],bp,[f['address'] for f in u['functions']]))
for sc in glob.glob(str(M/'src/game_*/**/*.unit.json'),recursive=True):
    d=json.load(open(sc))
    if d['state']!='exact':continue
    src=[p for p in Path(sc).parent.glob(Path(sc).name[:-10]+'.*') if p.suffix in('.c','.cpp')][0]
    units.append(('wave',src,M,d['compile'],d.get('check',[]),(M/d['bindings']) if d.get('bindings') else None,d['functions']))
hdrs=[h for h in (M/'include').glob('*.h') if pat.search(h.read_text(errors='replace'))]
res={'ok':0,'fail':[],'touched':0}
inc=out/'include';inc.mkdir()
for h in (M/'include').glob('*.h'):(inc/h.name).write_text(qualify(h.read_text(errors='replace')) if h in hdrs else h.read_text(errors='replace'))
for kind,src,root,cflags,kflags,bp,funcs in units:
    t=src.read_text(errors='replace')
    uses_hdr=any(('#include "%s"'%h.name) in t for h in hdrs)
    if not pat.search(t) and not uses_hdr:continue
    res['touched']+=1
    q=out/(src.stem+'_'+str(res['touched'])+src.suffix);q.write_text(qualify(t))
    obj=q.with_suffix('.o')
    if '#include' in t:
        pre=q.with_suffix('.i' if src.suffix=='.c' else '.ii')
        r=subprocess.run(['cpp','-P','-undef','-nostdinc','-I',str(inc),'-I',str(src.parent),str(q),'-o',str(pre)],capture_output=True,text=True)
        if r.returncode:res['fail'].append((str(src),'cpp',r.stderr[-200:]));continue
        cin=pre
    else:cin=q
    c=subprocess.run(['python3',str(M/'tools/ee-gcc/compile.py'),str(cin),'-o',str(obj)]+[x for x in cflags],capture_output=True,text=True,env=env)
    if c.returncode:res['fail'].append((str(src),'compile',c.stderr[-200:]));continue
    k=['python3',str(M/'tools/check.py'),'--original',str(orig),'--object',str(obj),'--all']+list(kflags)
    if bp:k+=['--bindings',str(bp)]
    r=subprocess.run(k,capture_output=True,text=True)
    try:d=json.loads(r.stdout);fs=d.get('functions',[d])
    except Exception:res['fail'].append((str(src),'check',r.stderr[-200:]));continue
    got={int(f['original_address'],0) for f in fs if f.get('status')=='MATCH'}
    bad=[a for a in funcs if int(a,0) not in got]
    if bad:res['fail'].append((str(src),'MISMATCH',bad))
    else:res['ok']+=1
print(json.dumps(res,indent=1)[:4000])
