import sys
p=sys.argv[1]+'/haifa-sched.c'; s=open(p).read()
def rep(o,n):
    global s
    assert o in s,o
    s=s.replace(o,n,1)
rep("	  if (cost > 1 || (cost == 1 && dw2_sv (8)))","	  if (cost >= 1 && dw2_sv (2048))\n	    break;\n	  if (cost > 1 && dw2_sv (4096))\n	    { queue_insn (insn, cost); ready[i] = ready[--n_ready]; break; }\n	  if (cost > 1 || (cost == 1 && dw2_sv (8)))")
i=s.index("  if (cost == 0)", s.index("\ninsn_cost (")); 
open(p,'w').write(s)
import re
j=s.index("\ninsn_cost ("); print(s[j:j+2600])
