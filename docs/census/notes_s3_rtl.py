import sys,re
# print condensed insns between uids in file
f,a,b=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
t=open(f).read()
on=False
for m in re.finditer(r'^\((insn|jump_insn|call_insn|code_label|note)[^ ]* (\d+) .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note)|\Z)',t,re.S|re.M):
    u=int(m.group(2))
    if u==a: on=True
    if on and m.group(1)!='note':
        s=re.sub(r'\s+',' ',m.group(0)); s=re.sub(r'\(nil\)','',s); s=re.sub(r':SI|/[a-z]\b','',s)
        print(s[:150])
    if u==b: on=False
