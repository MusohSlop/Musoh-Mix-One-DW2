#!/usr/bin/env python3
# Instrument local-alloc.c block_alloc: with DW2_LA set, print each qty in allocation order with
# birth/death, priority, the hard regs blocked over the fake and real windows, and the result.
import sys
p = sys.argv[1]
s = open(p).read()
helper = r'''
static unsigned long long
dw2_used_mask (q, b, d)
     int q, b, d;
{
  unsigned long long m = 0;
  int ins, r;
  for (ins = b; ins < d; ins++)
    for (r = 0; r < 64 && r < FIRST_PSEUDO_REGISTER; r++)
      if (TEST_HARD_REG_BIT (regs_live_at[ins], r))
        m |= 1ULL << r;
  return m;
}
'''
anchor = '/* Compare two quantities\' priority for getting real registers.'
assert anchor in s
s = s.replace(anchor, helper + '\n' + anchor, 1)
# forward decl near the top: insert before 'static void reg_is_born'
s = s.replace('static void reg_is_born\t\tPROTO((rtx, int));',
              'static void reg_is_born\t\tPROTO((rtx, int));\nstatic unsigned long long dw2_used_mask PROTO((int, int, int));', 1)
old = '''  for (i = 0; i < next_qty; i++)
    {
      q = qty_order[i];
      if (qty_phys_reg[q] < 0)
	{
#ifdef INSN_SCHEDULING'''
assert old in s
new = '''  if (getenv ("DW2_LA"))
    {
      fprintf (stderr, "LA block %d insns %d qtys %d\\n", b, insn_number, next_qty);
      for (i = 0; i < next_qty; i++)
	if (qty_phys_reg[i] >= 0)
	  fprintf (stderr, "LA sugg q%d r%d b%d d%d -> %d\\n", i, qty_first_reg[i],
		   qty_birth[i], qty_death[i], qty_phys_reg[i]);
    }
  for (i = 0; i < next_qty; i++)
    {
      q = qty_order[i];
      if (getenv ("DW2_LA") && qty_phys_reg[q] < 0)
	{
	  int fb = MAX (0, qty_birth[q] - 2 + qty_birth[q] % 2);
	  int fd = MIN (insn_number * 2 + 1, qty_death[q] + 2 - qty_death[q] % 2);
	  int rr;
	  fprintf (stderr, "LA ord %d q%d r%d", i, q, qty_first_reg[q]);
	  for (rr = reg_next_in_qty[qty_first_reg[q]]; rr >= 0; rr = reg_next_in_qty[rr])
	    fprintf (stderr, "+r%d", rr);
	  fprintf (stderr, " b%d d%d refs%d pri%d calls%d cls%d alt%d fake%llx real%llx\\n",
		   qty_birth[q], qty_death[q], qty_n_refs[q],
		   (int) (((double) (floor_log2 (qty_n_refs[q]) * qty_n_refs[q] * qty_size[q])
			   / (qty_death[q] - qty_birth[q])) * 10000),
		   qty_n_calls_crossed[q], (int) qty_min_class[q], (int) qty_alternate_class[q],
		   dw2_used_mask (q, fb, fd), dw2_used_mask (q, qty_birth[q], qty_death[q]));
	}
      if (qty_phys_reg[q] < 0)
	{
#ifdef INSN_SCHEDULING'''
s = s.replace(old, new, 1)
old2 = '''  /* Now propagate the register assignments
     to the pseudo regs belonging to the qtys.  */
'''
assert old2 in s
new2 = old2 + '''  if (getenv ("DW2_LA"))
    for (q = 0; q < next_qty; q++)
      fprintf (stderr, "LA res q%d r%d -> %d\\n", q, qty_first_reg[q], qty_phys_reg[q]);
'''
s = s.replace(old2, new2, 1)
open(p, 'w').write(s)
print('patched')
