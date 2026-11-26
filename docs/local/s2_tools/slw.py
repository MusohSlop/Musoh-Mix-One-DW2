"""SetLightWithLocal grid: forced-label device + explicit cursors (guest scratch s2/lead/slw)."""
import subprocess,itertools,sys,os,re
from concurrent.futures import ThreadPoolExecutor
W='/home/dw2/dw2-cache/s2/lead/slw/'
s=open('/home/dw2/wt/s2/src/game_c/011_light/SetLightWithLocal.c').read()
h=s[:s.index(' LightSnapshot snapshot;')]
tail=s[s.index(' sceVu0NormalLightMatrix(lmat'):]
def body(l1,l2init,l2for):
    return h+''' LightSnapshot snapshot;
 unsigned int source_address;
 LocalLight *l;
 float d,f;
 float *col, *dir;
 int i,j,k,active;
 int never = pos != 0;
'''+l1+l2init+l2for+'''
  active=l->active;
  if(active==0){ static void *keep=&&skip; do { skip: ; } while(0); continue; }
  d=ee_vu0_dist3d(pos,l->pos);
  if(d<l->radius){
   f=ee_div_s(l->radius-d,l->radius);
   if(active>0)f*=ee_div_s((float)l->count,(float)active);
   ee_vscale_xyzw(col,l->col,f);
   ee_vsub_xyzw(col-12,pos,l->pos);
  }
 }
'''+tail
COPY0=''' source_address = (unsigned int)&gLightInfo[2];
 for (i = 0; i < 3; source_address += sizeof(LightPair), i++) {
  ee_copy16(snapshot.direction[i], (const void *)source_address);
  ee_copy16(snapshot.color[i], (const void *)(source_address + sizeof(sceVu0FVECTOR)));
 }
'''
L1={'base':COPY0}
incs={'S':'source_address += 32','C':'col += 4','D':'dir += 4','I':'i++'}
for p in itertools.permutations('SCDI'):
    k=''.join(p)
    L1['cur_'+k]=''' { float *dir;
 source_address = (unsigned int)&gLightInfo[2];
 for (i = 0, dir = snapshot.direction[0], col = snapshot.color[0]; i < 3; '''+', '.join(incs[c] for c in p)+''') {
  ee_copy16(dir, (const void *)source_address);
  ee_copy16(col, (const void *)(source_address + sizeof(sceVu0FVECTOR)));
 } }
'''
for p in itertools.permutations('SCI'):
    k=''.join(p)
    L1['c_'+k]='''
 source_address = (unsigned int)&gLightInfo[2];
 for (i = 0, col = snapshot.color[0]; i < 3; '''+', '.join(incs[c] for c in p)+''') {
  ee_copy16(snapshot.direction[i], (const void *)source_address);
  ee_copy16(col, (const void *)(source_address + sizeof(sceVu0FVECTOR)));
 }
'''
L1['in_col']=COPY0.replace('source_address += sizeof(LightPair), i++','i++').replace(' }\n','  source_address += sizeof(LightPair);\n }\n')
L2={}
for n,e in {'s':'snapshot.color[0]','n':'(float *)((char *)snapshot.color + (never & 2))','o':'(float *)((char *)&snapshot + (never & 2) + 48)'}.items():
    L2[n+'1']=(' l=gLocalLight;\n','for(i=0,col='+e+';i<1;col+=4,i++,l++){')
    L2[n+'2']=(' col='+e+'; l=gLocalLight;\n','for(i=0;i<1;col+=4,i++,l++){')
    L2[n+'3']=(' i=0; l=gLocalLight; col='+e+';\n','for(;i<1;col+=4,i++,l++){')
    L2[n+'4']=('','for(l=gLocalLight,col='+e+',i=0;i<1;col+=4,i++,l++){')
for n,e in {'p':'snapshot.direction[i]','q':'(float *)((char *)&snapshot + i * 16)','d':'dir','r':'snapshot.color[i - 3]'}.items():
    L2[n+'1']=(' col='+e+'; l=gLocalLight;','for(i=0;i<1;col+=4,i++,l++){')
    L2[n+'2']=(' l=gLocalLight; col='+e+';','for(i=0;i<1;col+=4,i++,l++){')
    L2[n+'3']=(' l=gLocalLight;','for(col='+e+',i=0;i<1;col+=4,i++,l++){')
for k in list(L1):
    if k.startswith('cur_'): L1[k]=L1[k].replace(' { float *dir;','').replace(' } }',' }')
L1['dirgiv']=COPY0.replace('  ee_copy16(snapshot.direction[i],','  dir = snapshot.direction[i]; ee_copy16(dir,')
L1['c_CSI_dg']=L1['c_CSI'].replace('  ee_copy16(snapshot.direction[i],','  dir = snapshot.direction[i]; ee_copy16(dir,')
L1['c_CSI_pp']=L1['c_CSI'].replace('CSI','').replace('i < 3; ','i < 3; ').replace('ee_copy16(snapshot.direction[i],','ee_copy16(dir,').replace("i = 0, col","i = 0, dir = snapshot.direction[0], col").replace('i++','i++, dir += 4')
J='for(;j<1;col+=4,j++,l++){'
E='snapshot.direction[i]'
L2['j1']=(' j=0; l=gLocalLight; col='+E+';',J)
L2['j2']=(' l=gLocalLight; j=0; col='+E+';',J)
L2['j3']=(' j=0; col='+E+'; l=gLocalLight;',J)
L2['j4']=(' l=gLocalLight;','for(j=0,col='+E+';j<1;col+=4,j++,l++){')
L2['j5']=(' col='+E+'; j=0; l=gLocalLight;',J)
L2['k1']=(' k=i; i=0; l=gLocalLight; col=snapshot.direction[k];',J.replace('j','i'))
L2['k2']=(' k=i; l=gLocalLight; i=0; col=snapshot.direction[k];',J.replace('j','i'))
L2['k3']=(' k=i; i=0; col=snapshot.direction[k]; l=gLocalLight; ',J.replace('j','i'))
def run(x):
    a,b=x; f=W+'g_%s_%s.c'%(a,b); open(f,'w').write(body(L1[a],*L2[b]))
    o=subprocess.run(['python3','/home/dw2/dw2-cache/s2/t.py','src/game_c/011_light/SetLightWithLocal','--src',f,'--av','2.9-ee-991111a'],capture_output=True,text=True).stdout
    m=re.search(r'^score (\d+).*',o,re.M); return (int(m.group(1)) if m else 9999,a,b,m.group(0) if m else o[-200:])
sel=[(a,b) for a in ('c_CSI','c_CSI_dg','cur_CSDI','cur_CSID') for b in L2 if b[0] in 'jk']
with ThreadPoolExecutor(6) as ex: r=sorted(ex.map(run,sel))
for x in r[:14]: print(x)
