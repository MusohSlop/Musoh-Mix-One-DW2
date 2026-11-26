p = 'src/gcc/local-alloc.c'; s = open(p).read()
NL = chr(92) + 'n'
a = '''  /* Now propagate the register assignments
     to the pseudo regs belonging to the qtys.  */
'''
assert s.count(a) == 1
b = '''  if (getenv ("DIAG_LA"))
    {
      FILE *df = fopen (getenv ("DIAG_LA"), "a");
      fprintf (df, "block %d qtys %d insns %dNL", b, next_qty, insn_number);
      for (i = 0; i < next_qty; i++)
	{
	  int r;
	  q = qty_order[i];
	  fprintf (df, "ord %d q %d regs", i, q);
	  for (r = qty_first_reg[q]; r >= 0; r = reg_next_in_qty[r])
	    fprintf (df, " %d", r);
	  fprintf (df, " birth %d death %d refs %d pri %d sugg %d/%d phys %dNL", qty_birth[q], qty_death[q],
		   qty_n_refs[q], (int) (((double) (floor_log2 (qty_n_refs[q]) * qty_n_refs[q] * qty_size[q]) / (qty_death[q] - qty_birth[q])) * 10000), qty_phys_num_sugg[q], qty_phys_num_copy_sugg[q], qty_phys_reg[q]);
	}
      fclose (df);
    }
'''.replace('NL', NL)
s = s.replace(a, b + a)
# QTY_CMP_PRI is defined later in the file: move a copy up
pri = s[s.index('#define QTY_CMP_PRI(q)'):]
pri = pri[:pri.index('\n\n')]
s = s.replace(b, '#ifndef QTY_CMP_PRI\n' + pri + '\n#endif\n' + b, 1) if False else s
open(p, 'w').write(s)
