# ap3.py LREG LABEL LO HI "uid uid ..." OUT : rewrite window [LO,HI] in the given uid order, then run sim3
import sys,re,subprocess
base,label,LO,HI,ords,out=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),sys.argv[5].split(),sys.argv[6]
t=open(base).read(); i=t.index(label); j=t.index(';; End of basic block',i)
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',t[i:j])
ins=[(k,it) for k,it in enumerate(items) if it.startswith(('(insn','(jump','(call'))]
win=[k for n,(k,it) in enumerate(ins,1) if LO<=n<=HI]
byu={re.match(r'\(\w+(?:/\w+)* (\d+)',items[k]).group(1):k for k in win}
its=[items[k] for k in range(win[0])]+__import__('fixd').fix([items[byu[u]] for u in ords])+[items[k] for k in range(win[-1]+1,len(items))]
open(out,'w').write(t[:i]+'\n'.join(its)+t[j:])
print(subprocess.run(['python','-B','sim3.py',out,label],capture_output=True,text=True).stdout)
