set -e
cd /home/dw2/dw2-cache/s2; mkdir -p p14; cd p14
B=../bld
python3 - <<'P'
import re
s=open('/home/dw2/dw2-cache/s2/bld/od5d/src/gcc/reload1.c').read()
s0=open('/home/dw2/dw2-cache/s2/bld/od5/src/gcc/reload1.c').read()
assert s==s0
old=re.search(r"\t\t  /\* DW2 reconstruction \(11\): an equivalent register that this\n.*?reload_inherited\[r\] = ! dw2_equiv_is_output \(insn, regno\);\n",s,re.S).group(0)
A='''\t\t  /* DW2 reconstruction (14, replaces 11): an equivalent register
\t\t     that is not live before this insn is still used as the reload
\t\t     register, but the input reload is emitted rather than
\t\t     inherited (__ieee754_powf keeps mtc1 a0,$f0; KPutsVifTrans
\t\t     reloads kc+0x10000 into s0).  */
\t\t  {
\t\t    HARD_REG_SET dw2_live;

\t\t    REG_SET_TO_HARD_REG_SET (dw2_live, chain->live_before);
\t\t    compute_use_by_pseudos (&dw2_live, chain->live_before);
\t\t    reload_inherited[r]
\t\t      = TEST_HARD_REG_BIT (dw2_live, regno) != 0;
\t\t  }
'''
Bt=old+'''\t\t  /* DW2 reconstruction (14): the same when the equivalent register
\t\t     is neither live before this insn nor a spill register
\t\t     (KPutsVifTrans reloads kc+0x10000 into s0).  */
\t\t  if (spill_reg_order[regno] < 0)
\t\t    {
\t\t      HARD_REG_SET dw2_live;

\t\t      REG_SET_TO_HARD_REG_SET (dw2_live, chain->live_before);
\t\t      compute_use_by_pseudos (&dw2_live, chain->live_before);
\t\t      if (! TEST_HARD_REG_BIT (dw2_live, regno))
\t\t\treload_inherited[r] = 0;
\t\t    }
'''
open('reload1_A.c','w').write(s.replace(old,A)); open('reload1_B.c','w').write(s.replace(old,Bt))
P
for k in A B; do for v in od5 od5d; do
 ( d=t_$k$v; rm -rf $d; cp -a $B/$v $d; cp reload1_$k.c $d/src/gcc/reload1.c
 cd $d/gcc; sed -i "s#/dw2-cache/s2/bld/$v#/dw2-cache/s2/p14/$d#g" Makefile cp/Makefile 2>/dev/null || true
 make -j3 LDFLAGS="-static -no-pie" cc1 cc1plus > make14.log 2>&1 || { tail -5 make14.log; }
 grep -c "\-c " make14.log; mkdir -p ../../$k$v; strip -o ../../$k$v/cc1 cc1; strip -o ../../$k$v/cc1plus cc1plus; ls -la ../../$k$v ) &
done; done; wait
