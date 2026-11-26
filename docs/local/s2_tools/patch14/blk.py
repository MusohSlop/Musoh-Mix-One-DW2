import sys,re
t=open(sys.argv[1]).read()
n=sys.argv[2]
i=t.index('Start of basic block %s,'%n); j=t.index('End of basic block %s'%n)
for m in re.finditer(r'^\((?:insn|call_insn|jump_insn)(?:/\w+)? (\d+) .*?(?=^\(|\Z)',t[i:j],re.S|re.M):
    b=re.sub(r'\s+',' ',m.group(0)); 
    b=re.sub(r'\(insn_list.*','',b); b=re.sub(r'\(expr_list.*','',b)
    print(b[:170])
