"""Add DW2_SV trial switches (sched2 ranking rules) to a haifa-sched.c copy: sv.py SRC/gcc. Bits (sched2 only unless +1024):
1 no dependents-count tie-break; 2 no last-scheduled class; 4 dependents count ascending; 8 cost-1 hazard queued;
16 true-dep successors (cost<=1) wait a cycle; 32 reverse LUID tie; 64 class rank compares against the cycle's first insn;
128 anti/output deps cost 1 in priorities (insn_cost); 256 USE/CLOBBER do not use an issue slot;
512 newly ready insns appended at the list's low end (issue order untouched)."""
import os, sys
p = os.path.join(sys.argv[1], 'haifa-sched.c'); s = open(p).read()
if 'dw2_sv' in s: sys.exit('already patched')
s = s.replace('static int max_priority;', '''static int max_priority;
static rtx dw2_first;
''', 1) if False else s
hdr = '''
static int dw2_sv_mask = -1;
static int
dw2_sv (bit)
     int bit;
{
  if (dw2_sv_mask < 0)
    {
      char *e = getenv ("DW2_SV");
      dw2_sv_mask = e ? atoi (e) : 0;
    }
  return (dw2_sv_mask & bit) && (reload_completed || (dw2_sv_mask & 1024));
}
static rtx dw2_first;
'''
a = s.index('HAIFA_INLINE static int\nrank_for_schedule (x, y)') if 'HAIFA_INLINE static int\nrank_for_schedule (x, y)' in s else s.index('\nrank_for_schedule (x, y)')
a = s.rindex('\n\n', 0, a)
s = s[:a] + '\n' + hdr + s[a:]
def rep(o, n, cnt=1):
    global s
    assert s.count(o) >= 1, o
    s = s.replace(o, n, cnt)
rep('  if (last_scheduled_insn)\n    {\n      /* Classify', '  if (last_scheduled_insn && !dw2_sv (2))\n    {\n      rtx last_scheduled_insn_ = last_scheduled_insn;\n      /* Classify')
rep('find_insn_list (tmp, INSN_DEPEND (last_scheduled_insn))', 'find_insn_list (tmp, INSN_DEPEND (DW2L))')
rep('find_insn_list (tmp2, INSN_DEPEND (last_scheduled_insn))', 'find_insn_list (tmp2, INSN_DEPEND (DW2L))')
rep('insn_cost (last_scheduled_insn, link, tmp) == 1', 'insn_cost (DW2L, link, tmp) == 1')
rep('insn_cost (last_scheduled_insn, link, tmp2) == 1', 'insn_cost (DW2L, link, tmp2) == 1')
rep('rtx last_scheduled_insn_ = last_scheduled_insn;', 'rtx dw2l = (dw2_sv (64) && dw2_first) ? dw2_first : last_scheduled_insn;')
s = s.replace('DW2L', 'dw2l')
rep('  val = depend_count2 - depend_count1;\n  if (val)', '  val = depend_count2 - depend_count1;\n  if (dw2_sv (4))\n    val = -val;\n  if (val && !dw2_sv (1))')
rep('  return INSN_LUID (tmp) - INSN_LUID (tmp2);', '  if (dw2_sv (32))\n    return INSN_LUID (tmp2) - INSN_LUID (tmp);\n  return INSN_LUID (tmp) - INSN_LUID (tmp2);')
rep('	  if (cost > 1)\n	    {\n	      queue_insn (insn, cost);', '	  if (cost > 1 || (cost == 1 && dw2_sv (8)))\n	    {\n	      queue_insn (insn, cost);')
rep('	      last_scheduled_insn = insn;\n	      last = move_insn', '	      last_scheduled_insn = insn;\n	      if (can_issue_more == issue_rate)\n		dw2_first = insn;\n	      last = move_insn')
rep('	  if (effective_cost <= 1)\n	    ready[n_ready++] = next;', '	  if (dw2_sv (16) && effective_cost >= 1 && effective_cost <= 1)\n	    queue_insn (next, 1);\n	  else if (effective_cost <= 1)\n	    ready[n_ready++] = next;')
rep('	      can_issue_more--;\n#endif', '	      if (!(dw2_sv (256) && (GET_CODE (PATTERN (insn)) == USE || GET_CODE (PATTERN (insn)) == CLOBBER)))\n	      can_issue_more--;\n#endif')
open(p, 'w').write(s); print('patched')
