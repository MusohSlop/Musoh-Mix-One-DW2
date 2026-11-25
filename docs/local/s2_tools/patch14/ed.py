p='/home/dw2/dw2-cache/s2/hE/reload1.c'
s=open(p).read()
a="reload_inherited[r] = ! dw2_equiv_is_output (insn, regno);"
assert s.count(a)==1
s=s.replace(a,a+"""
		  if (getenv ("DW2_EQDEAD"))
		    {
		      HARD_REG_SET hs;
		      int live, live2;
		      REG_SET_TO_HARD_REG_SET (hs, chain->live_before);
		      compute_use_by_pseudos (&hs, chain->live_before);
		      live = TEST_HARD_REG_BIT (hs, regno) != 0;
		      CLEAR_HARD_REG_SET (hs);
		      REG_SET_TO_HARD_REG_SET (hs, chain->live_after);
		      compute_use_by_pseudos (&hs, chain->live_after);
		      live2 = TEST_HARD_REG_BIT (hs, regno) != 0;
		      fprintf (stderr, "EQ %s insn %d reg %d live %d %d inh %d const %d spill %d\n", current_function_name,
			       INSN_UID (insn), regno, live, live2, reload_inherited[r], CONSTANT_P (reload_in[r]), spill_reg_order[regno] >= 0);
		      if (! live)
			reload_inherited[r] = 0;
		    }""")
open(p,'w').write(s)
