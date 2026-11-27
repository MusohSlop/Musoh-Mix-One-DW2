#!/usr/bin/env python3
"""sosize.py SRC.cpp ORIG_SP.json SIZE... : compile the EU SetupObjects unit with a forced gcse expr table size and
report how many sw/lw sp-slot instructions differ from the original (0 = slots agree).  SIZE 0 = no override."""
import sys, os, re, json, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
REPO='/home/dw2/wt/f1'; TC=REPO+'/tools/ee-gcc'; CC1P='/home/dw2/dw2-cache/f1/bd/gcc/cc1plus'
src, origf = sys.argv[1], sys.argv[2]
NAMES='zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
orig=collections.Counter()
for l in open(origf):
    m=re.match(r'(sw|lw) (\w+),(-?\d+)\(sp\)',l)
    if m: orig[(m.group(1),m.group(2),int(m.group(3)))]+=1
work='/home/dw2/dw2-cache/f1/tmp'
ii=work+'/so_%d.ii'%os.getpid()
subprocess.run(['cpp','-P','-undef','-nostdinc','-DDW2_REGION=2','-I',REPO+'/include','-I',os.path.dirname(os.path.abspath(src)),'-x','c',src,'-o',ii],check=True)
def one(size):
    s='%s/so_%d_%s.s'%(work,os.getpid(),size.replace(':','_'))
    env=dict(os.environ); env['DW2_GCSE_DIAG']='1'
    sz,_,rest=size.partition(':'); sh,_,frm=rest.partition(':')
    if sz!='0': env['DW2_GCSE_EXPR']=sz
    if sh: env['DW2_GCSE_REGSHIFT']=sh
    if frm: env['DW2_GCSE_REGFROM']=frm
    r=subprocess.run([TC+'/qemu-i386',CC1P,'-quiet','-O2','-G','8','-fno-exceptions',ii,'-o',s],capture_output=True,text=True,env=env)
    if r.returncode: return size, 'FAIL '+r.stderr[-200:], ''
    c=collections.Counter(); fn=None; diag=''
    for line in open(s):
        m=re.match(r'\s+\.(ent|end)\s+(\S+)',line)
        if m: fn=m.group(2) if m.group(1)=='ent' else None
        if fn!='SetupObjects__8CScene00': continue
        m=re.match(r'\s+(sw|lw)\s+\$(\w+),(-?\d+)\(\$sp\)',line)
        if m:
            r_=m.group(2); r_=NAMES[int(r_)] if r_.isdigit() else r_
            c[(m.group(1),r_,int(m.group(3)))]+=1
    os.unlink(s)
    dg=[l for l in r.stderr.splitlines() if l.startswith('DW2GCSE')]
    return size, sum((orig-c).values()), ' | '.join(sorted(set(dg)))[:300]
with ThreadPoolExecutor(12) as ex:
    for size, d, dg in ex.map(one, sys.argv[3:]):
        print(size, d, dg if size=='0' else '')
os.unlink(ii)
