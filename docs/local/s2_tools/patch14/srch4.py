from srch import *
i=src.index(' int frame=*(int*)'); j=src.index(' for(id=0;id<256')
pre,post0=src[:i],src[j:]
fin="  final=&((PacketView *)&kc)->final_env;\n"
assert fin in post0
postN=post0.replace(fin,'')
decl=''' int frame;
 PacketView *view;
 sceVif1Packet *packet;
 RegisterPacket *restore,*fixed,*normal,*mosaic;
 EnvironmentPacket *sprite,*seat;
 unsigned int id;
 EnvironmentPacket *final;
 int i,j,mode;
'''
S={'F':'frame=*(int*)0x70003ffc;','V':'view=(PacketView*)&kc;','P':'packet=&gVif1Packet[frame];','S':'sprite=&view->sprite_env;','E':'final=&view->final_env;','G':'final=&((PacketView *)&kc)->final_env;','T':'seat=&view->seat_env;'}
for k in 'mnfr': S[k]=forms['A'](k)
res=[]; seen=set()
sw='(u_long128 *)&view->seat_env'
def go(o,post):
  if 'T' in o: post=post.replace(sw,'(u_long128 *)seat')
  if (o,post) in seen: return
  seen.add((o,post))
  sc,t=run(pre+decl+''.join(' '+S[k]+'\n' for k in o)+post,'z')
  res.append((sc,o,t[22:]))
for c in ('E','G'):
  for p in range(2,9):
    o=list('FVPrfnmS'); o.insert(p,c); go(''.join(o),postN)
    o=list('FVPSrfnm'); o.insert(p,c); go(''.join(o),postN)
for p in range(2,9):
    o=list('FVPrfnmS'); o.insert(p,'T'); go(''.join(o),post0)
    o=list('FVPSrfnm'); o.insert(p,'T'); go(''.join(o),post0)
for o in itertools.permutations('SET'):
    go('FVP'+''.join(o)+'rfnm',postN); go('FV'+''.join(o)+'Prfnm',postN)
res.sort()
for x in res[:14]: print(x)
