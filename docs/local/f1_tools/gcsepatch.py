"""gcsepatch.py: diagnostic only (run in <tree>/src/gcc).  DW2_GCSE_EXPR=n forces gcse's expression hash table size;
DW2_GCSE_DIAG=1 prints the insn count and table size to stderr."""
p = 'gcse.c'
s = open(p).read()
if 'DW2_GCSE_EXPR' not in s:
    old = "  expr_hash_table_size |= 1;"
    assert s.count(old) == 1
    new = old + r'''
  if (getenv ("DW2_GCSE_EXPR"))
    expr_hash_table_size = atoi (getenv ("DW2_GCSE_EXPR"));
  if (getenv ("DW2_GCSE_DIAG"))
    fprintf (stderr, "DW2GCSE n_insns %d expr_size %d\n", n_insns, expr_hash_table_size);'''
    s = s.replace(old, new)
    open(p, 'w').write(s)
print('ok')
s = open(p).read()
if 'DW2_GCSE_REGSHIFT' not in s:
    old = "\thash += ((unsigned) REG << 7) + regno;"
    assert s.count(old) == 1
    new = r'''	{
	  static int dw2_shift = 0x7fffffff, dw2_from;
	  if (dw2_shift == 0x7fffffff)
	    {
	      dw2_shift = getenv ("DW2_GCSE_REGSHIFT") ? atoi (getenv ("DW2_GCSE_REGSHIFT")) : 0;
	      dw2_from = getenv ("DW2_GCSE_REGFROM") ? atoi (getenv ("DW2_GCSE_REGFROM")) : FIRST_PSEUDO_REGISTER;
	    }
	  hash += ((unsigned) REG << 7) + regno + (regno >= dw2_from ? dw2_shift : 0);
	}'''
    s = s.replace(old, new)
    open(p, 'w').write(s)
print('ok2')
