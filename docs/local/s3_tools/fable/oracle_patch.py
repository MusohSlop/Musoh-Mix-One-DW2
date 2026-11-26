"""oracle_patch.py: diagnostic only.  Adds DW2_S1FORCE / DW2_S2FORCE to haifa-sched.c (run in bo/src/gcc).
A file of insn UIDs; while any ready insn is in the list, only the next listed UID may issue (the clock
advances until it is ready).  Insns not in the list are scheduled normally."""
p = 'haifa-sched.c'
s = open(p).read()
helper = r'''
static int dw2_force_n = -2, dw2_force_pos, dw2_force_list[4096], dw2_force_stall;
static void
dw2_force_load ()
{
  char *f = getenv (reload_completed ? "DW2_S2FORCE" : "DW2_S1FORCE");
  FILE *fp;
  dw2_force_n = 0; dw2_force_pos = 0; dw2_force_stall = 0;
  if (!f || !(fp = fopen (f, "r")))
    return;
  while (dw2_force_n < 4096 && fscanf (fp, "%d", &dw2_force_list[dw2_force_n]) == 1)
    dw2_force_n++;
  fclose (fp);
}
static int
dw2_force_in (uid)
     int uid;
{
  int k;
  for (k = dw2_force_pos; k < dw2_force_n; k++)
    if (dw2_force_list[k] == uid)
      return 1;
  return 0;
}
'''
a = s.index('\nschedule_block (bb, rgn_n_insns)')
a = s.rindex('\n\n', 0, a) + 1
s = s[:a] + helper + s[a:]
old = '''	  rtx insn = ready[i];
	  int cost = actual_hazard (insn_unit (insn), insn, clock_var, 0);

	  if (cost > 1)
	    {
	      queue_insn (insn, cost);'''
assert s.count(old) == 1
new = '''	  rtx insn = ready[i];
	  int cost = actual_hazard (insn_unit (insn), insn, clock_var, 0);

	  if (dw2_force_n > 0 && dw2_force_pos < dw2_force_n)
	    {
	      int k, any = 0, hit = -1;
	      for (k = 0; k < n_ready; k++)
		{
		  if (INSN_UID (ready[k]) == dw2_force_list[dw2_force_pos])
		    hit = k;
		  if (dw2_force_in (INSN_UID (ready[k])))
		    any = 1;
		}
	      if (hit >= 0)
		{
		  rtx t = ready[hit]; ready[hit] = ready[i]; ready[i] = t;
		  insn = t; cost = 0; dw2_force_pos++; dw2_force_stall = 0;
		}
	      else if (any || q_size > 0)
		{
		  /* is the wanted insn in this block at all?  only stall if a listed insn is ready */
		  if (any)
		    {
		      if (++dw2_force_stall > 400)
			{
			  fprintf (stderr, "DW2FORCE: stalled at uid %d (pos %d)\\n", dw2_force_list[dw2_force_pos], dw2_force_pos);
			  dw2_force_pos = dw2_force_n;
			}
		      else
			break;
		    }
		}
	    }

	  if (cost > 1)
	    {
	      queue_insn (insn, cost);'''
s = s.replace(old, new)
old2 = '''  /* no insns scheduled in this block yet */
  last_scheduled_insn = 0;
'''
assert s.count(old2) == 1
s = s.replace(old2, old2 + '''  dw2_force_load ();
''')
open(p, 'w').write(s)
print('patched')
