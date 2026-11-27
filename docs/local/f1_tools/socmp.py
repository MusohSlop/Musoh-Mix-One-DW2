#!/usr/bin/env python3
"""socmp.py SRC.cpp ORIG_SP.txt SIZE:SHIFT:FROM : print orig->ours slot mapping (in instruction order) for one setting."""
import sys, os, re, subprocess, collections
REPO='/home/dw2/wt/f1'; TC=REPO+'/tools/ee-gcc'; CC1P='/home/dw2/dw2-cache/f1/bd/gcc/cc1plus'
src, origf, spec = sys.argv[1:4]
NAMES='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
orig=[re.match(r'(sw|lw) (\w+),(-?\d+)\(sp\)',l).groups() for l in open(origf)]
work='/home/dw2/dw2-cache/f1/tmp'; ii=work+'/sc_%d.ii'%os.getpid(); s=work+'/sc_%d.s'%os.getpid()
subprocess.run(['cpp','-P','-undef','-nostdinc','-DDW2_REGION=2','-I',REPO+'/include','-x','c',src,'-o',ii],check=True)
env=dict(os.environ); sz,_,rest=spec.partition(':'); sh,_,frm=rest.partition(':')
if sz!='0': env['DW2_GCSE_EXPR']=sz
if sh: env['DW2_GCSE_REGSHIFT']=sh
if frm: env['DW2_GCSE_REGFROM']=frm
keep = len(sys.argv) > 4
r=subprocess.run([TC+'/qemu-i386',CC1P,'-quiet','-O2','-G','8','-fno-exceptions',*(['-dG','-dg','-dl'] if keep else []),ii,'-o',s],capture_output=True,text=True,env=env)
ours=[]; fn=None
for line in open(s):
    m=re.match(r'\s+\.(ent|end)\s+(\S+)',line)
    if m: fn=m.group(2) if m.group(1)=='ent' else None
    if fn!='SetupObjects__8CScene00': continue
    m=re.match(r'\s+(sw|lw)\s+\$(\w+),(-?\d+)\(\$sp\)',line)
    if m:
        r_=m.group(2); r_=NAMES[int(r_)] if r_.isdigit() else r_
        ours.append((m.group(1),r_,m.group(3)))
mp=collections.OrderedDict(); bad=0
if len(orig)!=len(ours): print('LEN', len(orig), len(ours))
for a,b in zip(orig,ours):
    if a[:2]!=b[:2]: bad+=1; continue
    mp.setdefault(int(a[2]),collections.Counter())[int(b[2])]+=1
print('order-mismatch', bad)
print(' '.join('%d>%s'%(k,'/'.join(str(x) for x in v)) for k,v in sorted(mp.items()) if k>=288))
if keep: print(ii, s)
else: os.unlink(ii); os.unlink(s)
