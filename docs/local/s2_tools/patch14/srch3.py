from srch import *
i=src.index(' int frame=*(int*)'); j=src.index(' for(id=0;id<256')
pre,post=src[:i],src[j:]
decl=''' int frame;
 PacketView *view;
 sceVif1Packet *packet;
 RegisterPacket *restore,*fixed,*normal,*mosaic;
 EnvironmentPacket *sprite;
 unsigned int id;
 EnvironmentPacket *final;
 int i,j,mode;
'''
S={'F':'frame=*(int*)0x70003ffc;','V':'view=(PacketView*)&kc;','P':'packet=&gVif1Packet[frame];','S':'sprite=&view->sprite_env;'}
for k in 'mnfr': S[k]=forms['A'](k)
res=[]; seen=set()
core='rfnm'
for P in range(0,6):
  for Sx in range(0,7):
    for base in ('FV','VF'):
      o=list(core); o.insert(min(P,len(o)),'P'); o.insert(min(Sx,len(o)),'S')
      o=base+''.join(o)
      if o in seen: continue
      seen.add(o)
      sc,t=run(pre+decl+''.join(' '+S[k]+'\n' for k in o)+post,'z')
      res.append((sc,o,t[22:]))
res.sort()
for x in res[:14]: print(x)
