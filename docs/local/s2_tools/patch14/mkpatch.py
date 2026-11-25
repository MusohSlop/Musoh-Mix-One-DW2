p='/home/dw2/dw2-cache/s2/bld/od5d/src/gcc/reload1.c'
s=open(p).read()
i=s.index("		  /* DW2 reconstruction (11): an equivalent register that this")
j=s.index("		  reload_inherited[r] = ! dw2_equiv_is_output (insn, regno);\n")
e=j+len("		  reload_inherited[r] = ! dw2_equiv_is_output (insn, regno);\n")
new='''		  /* DW2 reconstruction (14, replaces 11): an equivalent register
		     that is not live before this insn is still used as the reload
		     register, but the input reload is emitted rather than
		     inherited (__ieee754_powf keeps mtc1 a0,$f0; KPutsVifTrans
		     reloads kc+0x10000 into s0).  */
		  {
		    HARD_REG_SET dw2_live;

		    REG_SET_TO_HARD_REG_SET (dw2_live, chain->live_before);
		    compute_use_by_pseudos (&dw2_live, chain->live_before);
		    reload_inherited[r]
		      = TEST_HARD_REG_BIT (dw2_live, regno) != 0;
		  }
'''
open('/home/dw2/dw2-cache/s2/hE/reload1_14.c','w').write(s[:i]+new+s[e:])
