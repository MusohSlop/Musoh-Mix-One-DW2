import re
RR=r'\(reg(?:/\w)*:\w+ (\d+)'
def split(it):
    pe=it.find('(expr_list:REG_'); return (it,'') if pe<0 else (it[:pe],it[pe:])
def fix(witems):
    """recompute REG_DEAD notes inside a reordered window (regs that died in the window originally)"""
    P=[split(x) for x in witems]; dead=set()
    for pat,nt in P: dead|=set(int(x) for x in re.findall(r'REG_DEAD '+RR,nt))
    refs=[]
    for pat,nt in P:
        if not pat.startswith(('(insn','(jump','(call')): refs.append((set(),set())); continue
        s=set(int(x) for x in re.findall(r'\((?:set|clobber) '+RR,pat))|set(int(x) for x in re.findall(r'\(set \(subreg(?:/\w)*:\w+ '+RR,pat))
        a=set(int(x) for x in re.findall(RR,pat)); refs.append((a-s if True else a, s))
    # uses that are also sets (r = r op c) count as use+set
    out=[]
    for k,(pat,nt) in enumerate(P):
        nt2=re.sub(r'REG_DEAD (\(reg)',r'REG_XDEAD \1',nt)
        add=[]
        uses=set(int(x) for x in re.findall(RR,pat))-refs[k][1] if pat.startswith(('(insn','(jump','(call')) else set()
        for r in uses:
            if r not in dead: continue
            nxt=None
            for m in range(k+1,len(P)):
                u,s=refs[m]
                if r in u: nxt='use'; break
                if r in s:
                    pm=P[m][0]; allr=set(int(x) for x in re.findall(RR,pm))
                    nxt='use' if (r in allr and len(re.findall(RR.replace('(\d+)',str(r)+r'\b'),pm))>1) else 'set'; break
            if nxt!='use': add.append(r)
        if add:
            extra=''.join('(expr_list:REG_DEAD (reg:SI %d)\n        '%r for r in add)
            nt2=extra+nt2 if nt2 else extra+'(nil)'+')'*len(add)
        out.append(pat+nt2)
    return out
