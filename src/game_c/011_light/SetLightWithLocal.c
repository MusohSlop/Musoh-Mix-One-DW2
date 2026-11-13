#include "ee_macros.h"
#include "011_light.h"
/* Blocker: the local-light colour scale is `lqc2 vf4 ; mfc1 t0 ; qmtc2 t0,vf5 ;
   vmulx.xyzw vf6,vf4,vf5x ; sqc2 vf6` (census: SetLightWithLocal, renew_frame_horse,
   swing_object), which ee_macros.h does not provide yet; written in C here. */
typedef struct LightPair {float dir[4],col[4];} LightPair;
typedef struct LocalLight {float pos[4],col[4];int active,count;float radius,pad;} LocalLight;
extern LightPair gLightInfo[3];
extern LocalLight gLocalLight[1];
extern float Ambient[4];
extern void sceVu0NormalLightMatrix(float (*)[4],float *,float *,float *);
extern void sceVu0LightColorMatrix(float (*)[4],float *,float *,float *,float *);
void SetLightWithLocal(float (*lmat)[4],float (*cmat)[4],float *pos)
{
 sceVu0FVECTOR dir[3],col[3];
 LightPair *src;
 LocalLight *l;
 float d,f;
 int i;
 src=&gLightInfo[2];
 for(i=0;i<3;i++,src++){ee_copy16(dir[i],src->dir);ee_copy16(col[i],src->col);}
 l=gLocalLight;
 for(i=0;i<1;i++,l++){
  if(l->active==0)continue;
  d=ee_vu0_dist3d(pos,l->pos);
  if(d<l->radius){
   f=ee_div_s(l->radius-d,l->radius);
   if(l->active>0)f*=ee_div_s((float)l->count,(float)l->active);
   col[i][0]=l->col[0]*f;col[i][1]=l->col[1]*f;col[i][2]=l->col[2]*f;col[i][3]=l->col[3]*f;
   ee_vsub_xyzw(dir[i],pos,l->pos);
  }
 }
 sceVu0NormalLightMatrix(lmat,gLightInfo[0].dir,gLightInfo[1].dir,dir[0]);
 sceVu0LightColorMatrix(cmat,gLightInfo[0].col,gLightInfo[1].col,col[0],Ambient);
}
