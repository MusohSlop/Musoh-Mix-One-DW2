#include "ee_macros.h"
#include "011_light.h"
typedef struct Light448 {float position[4],color[4],radius,pad[3];unsigned flags,phase;float amount,pad60;} Light448;
typedef struct LightPair {float dir[4],col[4];} LightPair;
extern Light448 *Stage_lightp;
extern float Light_chara0[4];
extern LightPair gLightInfo[3];
extern float gZeroVector[4];
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0ClampVector(float *,float *,float,float);
void set_stage_light(unsigned flags,float *pos,float *scale)
{
 sceVu0FVECTOR col,tmp;
 float s,d;
 Light448 *l;
 unsigned idx;
 if(flags&0x10)s=*scale-8.96f;else s=*scale+8.96f;
 if(s<38.4f)s=38.4f;else if(s>128.0f)s=128.0f;
 *scale=s;
 sceVu0ScaleVector(col,Light_chara0,s);
 gLightInfo[0].col[0]=col[0];gLightInfo[0].col[1]=col[1];gLightInfo[0].col[2]=col[2];gLightInfo[0].col[3]=0.0f;
 idx=flags&0xf80;
 if(idx){
  l=&Stage_lightp[idx>>7];
  l->flags|=1;
  d=ee_vu0_dist3d(pos,l->position);
  if(!(l->radius<d)){
   ee_vsub_xyzw(tmp,pos,l->position);
   gLightInfo[1].dir[0]=tmp[0];gLightInfo[1].dir[2]=tmp[2];gLightInfo[1].dir[1]=tmp[1];gLightInfo[1].dir[3]=1.0f;
   sceVu0ScaleVector(tmp,l->color,ee_div_s(l->radius-d,l->radius)*128.0f);
   sceVu0ClampVector(tmp,tmp,0.0f,255.0f);
   gLightInfo[1].col[3]=0.0f;
   gLightInfo[1].col[0]=tmp[0];gLightInfo[1].col[1]=tmp[1];gLightInfo[1].col[2]=tmp[2];
   return;
  }
 }
 gLightInfo[1].dir[0]=gZeroVector[0];gLightInfo[1].dir[3]=1.0f;
 gLightInfo[1].col[0]=gZeroVector[0];gLightInfo[1].col[1]=gZeroVector[1];gLightInfo[1].col[2]=gZeroVector[2];gLightInfo[1].col[3]=0.0f;
 gLightInfo[1].dir[1]=gZeroVector[1];gLightInfo[1].dir[2]=gZeroVector[2];
}
