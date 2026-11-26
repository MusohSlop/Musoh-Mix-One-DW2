import sys,re
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
for l in sys.stdin:
    l=l.rstrip('\n')
    # left offset at col 2, right offset after the marker column
    m=re.match(r'\s*([0-9a-f]{2,4}) ',l); L=int(m.group(1),16) if m else None
    r=re.search(r'\s([mr<>|*i ])\s+([0-9a-f]{2,4}) [0-9a-f]{8} ',l[40:])
    R=int(r.group(2),16) if r else None
    if (L is not None and lo<=L<=hi) or (L is None and R is not None and lo<=R<=hi):
        print(re.sub(r'\s+R_MIPS\S+ \S+','',re.sub(r' [0-9a-f]{8} ',' ',l))[:130])
