#include "ee_macros.h"
#include "011_light.h"
typedef struct StageLight {
    sceVu0FVECTOR position;
    sceVu0FVECTOR color;
    float radius;
    float pad[3];
    unsigned int flags, phase;
    float amount, pad60;
} StageLight;

/* load_stage_light reads one 2048-byte sector. */
typedef struct StageLightTable {
    unsigned char header[64];
    StageLight light[31];
} StageLightTable;

typedef struct LightPair {
    sceVu0FVECTOR dir, col;
} LightPair;

extern StageLightTable *Stage_lightp;
extern float Light_chara0[4];
extern LightPair gLightInfo[3];
extern float gZeroVector[4];
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0ClampVector(float *,float *,float,float);
void set_stage_light(unsigned flags,float *pos,float *scale)
{
 sceVu0FVECTOR col,tmp;
 float s,d;
 StageLight *l, *next;
 LightPair *output;
 unsigned idx;
 if(flags&0x10)s=*scale-8.96f;else s=*scale+8.96f;
 if(s<38.4f)s=38.4f;else if(s>128.0f)s=128.0f;
 *scale=s;
 sceVu0ScaleVector(col,Light_chara0,s);
 output = gLightInfo;
 output->col[0] = col[0];
 output->col[1] = col[1];
 output->col[2] = col[2];
 output->col[3] = 0.0f;
 idx=flags&0xf80;
 if(idx){
  next=&Stage_lightp->light[idx>>7];
  l=next-1;
  l->flags|=1;
  d=ee_vu0_dist3d(pos,l->position);
  if(!(l->radius<d)){
   LightPair *pair;
   ee_vsub_xyzw(tmp,pos,l->position);
   {float x=tmp[0],y=tmp[1],z=tmp[2];
   pair=output+1;
   pair->dir[0]=x;pair->dir[1]=y;pair->dir[2]=z;pair->dir[3]=1.0f;}
   sceVu0ScaleVector(tmp,next[-1].color,ee_div_s(l->radius-d,l->radius)*128.0f);
   sceVu0ClampVector(tmp,tmp,0.0f,255.0f);
   {float x=tmp[0],y=tmp[1],z=tmp[2];
   pair->col[0]=x;pair->col[1]=y;pair->col[2]=z;pair->col[3]=0.0f;}
   return;
  }
 }
 {LightPair *pair;float x,y,z;
 /* FAKEMATCH: the fallback reads gZeroVector through the selector pointer `next`. That pseudo already
    spans blocks, so local-alloc cannot tie the %hi(gZeroVector) temp to the base (it stays in v0, the
    base takes v1 like `next`, and bc1t keeps the lui in its delay slot). */
 next=(StageLight *)gZeroVector;
 x=next->position[0];y=next->position[1];z=next->position[2];
 pair=output+1;
 pair->dir[0]=x;pair->dir[1]=y;pair->dir[2]=z;pair->dir[3]=1.0f;
 pair->col[0]=x;pair->col[1]=y;pair->col[2]=z;pair->col[3]=0.0f;}
}
