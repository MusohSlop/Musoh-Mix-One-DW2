import sys,re
exec(open('ana.py').read().split('base_order=')[0].replace("base,label,HF=sys.argv[1],sys.argv[2],sys.argv[3]","base,label=sys.argv[1],sys.argv[2]"))
bo=[uid(x) for x in items if uid(x)]
for ms in sys.argv[3:]:
    o=list(bo)
    for m in ms.split():
        a,b=m.split('<'); o.remove(a); o.insert(o.index(b) if b!='END' else len(o),a)
    show(o,ms.ljust(22))
