"""oracle_patch2.py: diagnostic only.  DW2_S1DEPS / DW2_S2DEPS: lines "A B k" add (k=a anti, t true) or remove (k=x)
a dependence of insn B on insn A.  DW2_S1PRIO / DW2_S2PRIO: lines "UID delta" added to the priority after set_priorities."""
p = 'haifa-sched.c'
s = open(p).read()
helper = r'''
static void
dw2_extra_deps (head, tail)
     rtx head, tail;
{
  char *f = getenv (reload_completed ? "DW2_S2DEPS" : "DW2_S1DEPS");
  FILE *fp;
  int a, b; char k[8];
  if (!f || !(fp = fopen (f, "r")))
    return;
  while (fscanf (fp, "%d %d %7s", &a, &b, k) == 3)
    {
      rtx x, ia = 0, ib = 0, stop = NEXT_INSN (tail);
      for (x = head; x != stop; x = NEXT_INSN (x))
	{
	  if (INSN_UID (x) == a) ia = x;
	  if (INSN_UID (x) == b) ib = x;
	}
      if (!ia || !ib)
	continue;
      if (k[0] == 'x')
	{
	  rtx prev = 0, link;
	  for (link = LOG_LINKS (ib); link; prev = link, link = XEXP (link, 1))
	    if (XEXP (link, 0) == ia)
	      {
		if (prev) XEXP (prev, 1) = XEXP (link, 1);
		else LOG_LINKS (ib) = XEXP (link, 1);
		break;
	      }
	}
      else
	add_dependence (ib, ia, k[0] == 't' ? 0 : REG_DEP_ANTI);
    }
  fclose (fp);
}
static void
dw2_extra_prio (head, tail)
     rtx head, tail;
{
  char *f = getenv (reload_completed ? "DW2_S2PRIO" : "DW2_S1PRIO");
  FILE *fp;
  int a, d;
  if (!f || !(fp = fopen (f, "r")))
    return;
  while (fscanf (fp, "%d %d", &a, &d) == 2)
    {
      rtx x, stop = NEXT_INSN (tail);
      for (x = head; x != stop; x = NEXT_INSN (x))
	if (INSN_UID (x) == a && GET_CODE (x) != NOTE)
	  INSN_PRIORITY (x) += d;
    }
  fclose (fp);
}
'''
a = s.index('\ncompute_block_backward_dependences (bb)')
a = s.rindex('\n\n', 0, a) + 1
s = s[:a] + helper + s[a:]
old = '''  sched_analyze (head, tail);
  add_branch_dependences (head, tail);
'''
assert s.count(old) == 1
s = s.replace(old, old + '  dw2_extra_deps (head, tail);\n')
old = '''      (void) priority (insn);
    }

  return n_insn;
}'''
assert s.count(old) == 1
s = s.replace(old, '''      (void) priority (insn);
    }
  dw2_extra_prio (head, tail);

  return n_insn;
}''')
open(p, 'w').write(s)
print('patched2')
