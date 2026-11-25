from srch import *
D=' RegisterPacket *restore,*fixed,*normal,*mosaic;'
assert D in src
res=[]
for d in itertools.permutations('mnfr'):
    dd=' RegisterPacket '+','.join('*'+f[k] for k in d)+';'
    for o in itertools.permutations('mnfr'):
        st=' '.join(forms['A'](k) for k in o)
        sc,t=run(src.replace(D,dd).replace(top,' '+st+'\n'),'y')
        res.append((sc,''.join(d),''.join(o),t[22:]))
res.sort()
for x in res[:16]: print(x)
print([x for x in res if x[2]=='rfnm'][:3])
