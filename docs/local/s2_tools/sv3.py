import sys
p=sys.argv[1]+'/haifa-sched.c'; s=open(p).read()
def rep(o,n):
    global s
    assert o in s,o
    s=s.replace(o,n,1)
# move helper before insn_cost
a=s.index('\nstatic int dw2_sv_mask'); b=s.index('static rtx dw2_first;\n')+len('static rtx dw2_first;\n')
h=s[a:b]; s=s[:a]+s[b:]
k=s.index('\ninsn_cost (insn, link, used)'); k=s.rindex('\n\n',0,k); s=s[:k]+'\n'+h+s[k:]
rep("  if (INSN_CODE (used) < 0)\n    LINK_COST_FREE (link) = 1;","  if (INSN_CODE (used) < 0 && !dw2_sv (16384))\n    LINK_COST_FREE (link) = 1;")
rep("  if (LINK_COST_FREE (link))\n    cost = 1;","  if (LINK_COST_FREE (link))\n    cost = (dw2_sv (8192) && REG_NOTE_KIND (link) != 0) ? 0 : 1;")
rep("this_priority = insn_cost (insn, 0, 0);","this_priority = dw2_sv (65536) ? 1 : insn_cost (insn, 0, 0);")
open(p,'w').write(s)
