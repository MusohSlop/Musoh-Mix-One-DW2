"""gpatch.py: diagnostic only (run in f1/bo/src/gcc).  DW2_NOALLOC="89,90": those pseudos lose their hard
register after global allocation, before reload.  DW2_GDIAG=file: appends allocno order and results."""
p = 'global.c'
s = open(p).read()
if 'DW2_NOALLOC' not in s:
    old = "      build_insn_chain (get_insns ());\n      retval = reload (get_insns (), 1, file);"
    new = r'''      {
	char *dw2 = getenv ("DW2_NOALLOC");
	while (dw2 && *dw2)
	  {
	    int r = atoi (dw2);
	    if (r >= FIRST_PSEUDO_REGISTER && r < max_regno)
	      reg_renumber[r] = -1;
	    while (*dw2 && *dw2 != ',') dw2++;
	    if (*dw2 == ',') dw2++;
	  }
      }
      build_insn_chain (get_insns ());
      retval = reload (get_insns (), 1, file);'''
    assert old in s
    s = s.replace(old, new)
    open(p, 'w').write(s)
print('ok')
