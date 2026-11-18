#include "ee_macros.h"
#include "011_light.h"
/* Local light: distance attenuation of the colour (ee_vscale_xyzw) and direction from the light. */
typedef struct LightPair {sceVu0FVECTOR dir,col;} LightPair;
typedef struct LocalLight {sceVu0FVECTOR pos,col;int active,count;float radius,pad;} LocalLight;
typedef struct LightSnapshot {
 sceVu0FVECTOR direction[3], color[3];
} LightSnapshot;
extern LightPair gLightInfo[3];
extern LocalLight gLocalLight[1];
extern sceVu0FVECTOR Ambient;
extern void sceVu0NormalLightMatrix(float (*)[4],float *,float *,float *);
extern void sceVu0LightColorMatrix(float (*)[4],float *,float *,float *,float *);
void SetLightWithLocal(float (*lmat)[4],float (*cmat)[4],float *pos)
{
 LightSnapshot snapshot;
 unsigned int source_address;
 LocalLight *l;
 float d,f;
 int i,active;
 /* The native snapshot starts at the third light and spans adjacent BSS storage. */
 source_address = (unsigned int)&gLightInfo[2];
 for (i = 0; i < 3; source_address += sizeof(LightPair), i++) {
  ee_copy16(snapshot.direction[i], (const void *)source_address);
  ee_copy16(snapshot.color[i], (const void *)(source_address + sizeof(sceVu0FVECTOR)));
 }
 l=gLocalLight;
 for(i=0;i<1;i++,l++){
  active=l->active;
  if(active==0)continue;
  d=ee_vu0_dist3d(pos,l->pos);
  if(d<l->radius){
   f=ee_div_s(l->radius-d,l->radius);
   if(active>0)f*=ee_div_s((float)l->count,(float)active);
   ee_vscale_xyzw(snapshot.color[i],l->col,f);
   ee_vsub_xyzw(snapshot.direction[i],pos,l->pos);
  }
 }
 sceVu0NormalLightMatrix(lmat,gLightInfo[0].dir,gLightInfo[1].dir,snapshot.direction[0]);
 sceVu0LightColorMatrix(cmat,gLightInfo[0].col,gLightInfo[1].col,snapshot.color[0],Ambient);
}
