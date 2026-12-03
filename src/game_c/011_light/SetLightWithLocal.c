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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 __UINTPTR_TYPE__ source_address;
#else
 unsigned int source_address;
#endif
 LocalLight *l;
 float d,f;
 float *col;
 int i,last,active;

 /* The native snapshot starts at the third light and spans adjacent BSS storage. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 source_address = (__UINTPTR_TYPE__)&gLightInfo[2];
#else
 source_address = (unsigned int)&gLightInfo[2];
#endif
 for (i = 0, col = snapshot.color[0]; i < 3; col += 4, source_address += sizeof(LightPair), i++) {
  ee_copy16(snapshot.direction[i], (const void *)source_address);
  ee_copy16(col, (const void *)(source_address + sizeof(sceVu0FVECTOR)));
 }
 /* FAKEMATCH: the first colour is addressed as the element after the last direction (index 3 from the
    copy loop); the original starts the cursor at the colour directly. */
 last=i;
 i=0;
 l=gLocalLight;
 col=snapshot.direction[last];
 for(;i<1;col+=4,i++,l++){
  active=l->active;
  if(active==0){
   /* FAKEMATCH: the address of the label keeps it (and the loop note in front of it) alive through
      reorg. The original has an aligned loop label here whose source reference left no code. */
   static void *keep=&&skip;
   do { skip: ; } while(0);
   continue;
  }
  d=ee_vu0_dist3d(pos,l->pos);
  if(d<l->radius){
   f=ee_div_s(l->radius-d,l->radius);
   if(active>0)f*=ee_div_s((float)l->count,(float)active);
   ee_vscale_xyzw(col,l->col,f);
   ee_vsub_xyzw(col-12,pos,l->pos);
  }
 }
 sceVu0NormalLightMatrix(lmat,gLightInfo[0].dir,gLightInfo[1].dir,snapshot.direction[0]);
 sceVu0LightColorMatrix(cmat,gLightInfo[0].col,gLightInfo[1].col,snapshot.color[0],Ambient);
}
