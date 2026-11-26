import sys,re
# blk.py DUMP BLOCKNO : condensed insns of a basic block, in dump order
t=open(sys.argv[1]).read(); b=sys.argv[2]
k=t.index(';; Start of basic block %s,'%b); e=t.index(';; End of basic block %s'%b,k)
body=t[k:e]
for m in re.finditer(r'^\((insn|jump_insn|call_insn)[^ ]* (\d+) .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note|barrier)|\Z)',body,re.S|re.M):
    s=re.split(r'\(insn_list|\(expr_list',m.group(0))[0]
    s=re.sub(r'\s+',' ',s); s=re.sub(r':SI|/[a-z]\b','',s)
    s=re.sub(r'^\((?:insn|jump_insn|call_insn)\S* \d+ \d+ \d+ ','',s)
    print(m.group(2), s[:140])
