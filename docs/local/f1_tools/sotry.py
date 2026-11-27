#!/usr/bin/env python3
"""sotry.py ORIG_SP.txt SRC.cpp... : for each EU variant of the SetupObjects unit print gcse insn count/table size, the pseudo
numbers of the two inlined CHumanObj objects ((plus rX 432) exprs), and the count of sp-slot instructions that differ from the original."""
import sys, os, re, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
REPO='/home/dw2/wt/f1'; TC=REPO+'/tools/ee-gcc'; CC1P='/home/dw2/dw2-cache/f1/bd/gcc/cc1plus'
NAMES='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
orig=[re.match(r'(sw|lw) (\w+),(-?\d+)\(sp\)',l).groups() for l in open(sys.argv[1])]
work='/home/dw2/dw2-cache/f1/tmp'
def one(src):
    tag=os.path.basename(src).replace('.','_')+str(os.getpid()); ii=f'{work}/{tag}.ii'; s=f'{work}/{tag}.s'
    r=subprocess.run(['cpp','-P','-undef','-nostdinc','-DDW2_REGION=2','-I',REPO+'/include','-x','c',src,'-o',ii],capture_output=True,text=True)
    if r.returncode: return src,'CPP FAIL '+r.stderr[-300:]
    env=dict(os.environ); env['DW2_GCSE_DIAG']='1'
    r=subprocess.run([TC+'/qemu-i386',CC1P,'-quiet','-O2','-G','8','-fno-exceptions','-dG',ii,'-o',s],capture_output=True,text=True,env=env)
    if r.returncode: return src,'CC FAIL '+r.stderr[-400:]
    dg=sorted(set(l for l in r.stderr.splitlines() if l.startswith('DW2GCSE')))
    g=open(ii+'.gcse',errors='replace').read()
    regs=re.findall(r'\(plus:SI \(reg(?:/\w)*:SI (\d+)\)\s*\(const_int 432\)\)',g[g.find('Expression hash table'):g.find('\nPRE:')])
    ours=[]; fn=None; n=0
    for line in open(s):
        m=re.match(r'\s+\.(ent|end)\s+(\S+)',line)
        if m: fn=m.group(2) if m.group(1)=='ent' else None
        if fn!='SetupObjects__8CScene00': continue
        if re.match(r'\s+[a-z]',line): n+=1
        m=re.match(r'\s+(sw|lw)\s+\$(\w+),(-?\d+)\(\$sp\)',line)
        if m:
            r_=m.group(2); r_=NAMES[int(r_)] if r_.isdigit() else r_
            ours.append((m.group(1),r_,m.group(3)))
    bad=sum(1 for a,b in zip(orig,ours) if a!=b)+abs(len(orig)-len(ours))
    for f in (ii,s,ii+'.gcse'):
        try: os.unlink(f)
        except OSError: pass
    return src, f"{' '.join(dg)[8:]} obj={','.join(sorted(set(regs),key=int))} lines={n} sp={len(ours)} slotdiff={bad}"
with ThreadPoolExecutor(8) as ex:
    for src,res in ex.map(one, sys.argv[2:]): print(os.path.basename(src), res)
