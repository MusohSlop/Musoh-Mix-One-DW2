import re,sys
t=open(sys.argv[1]).read(); i=t.index(sys.argv[2]); j=t.index(';; End of basic block',i); b=t[i:j]
items=re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|code_label|barrier)(?:/[a-z]+)* )',b)
n=0
lo,hi=int(sys.argv[3]),int(sys.argv[4])
for it in items:
    if not it.startswith(('(insn','(jump','(call','(code_label')): continue
    n+=1
    if not lo<=n<=hi: continue
    u=re.match(r'\(\w+(?:/\w+)* (\d+)',it).group(1)
    pe=it.find('(expr_list:REG_'); pat=it if pe<0 else it[:pe]; notes='' if pe<0 else it[pe:]
    pat=re.sub(r'\(reg(?:/\w)*:(\w+) (\d+)(?: \w+)?\)',r'r\2',pat); pat=re.sub(r'\s+',' ',pat)
    pat=re.sub(r'^\(insn(?:/\w+)? \d+ \d+ \d+ ','',pat); pat=re.sub(r' \d+ \{.*$','',pat)
    nt=' '.join(k[4]+x for k,x in re.findall(r'(REG_\w+) \(reg(?:/\w)*:\w+ (\d+)',notes))
    print(n,u,pat[:90],'|',nt)
