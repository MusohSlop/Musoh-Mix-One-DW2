#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define AIM_U0 480
#define AIM_V0 56
#define AIM_U1 511
#define AIM_V1 87
#else
#define AIM_U0 392
#define AIM_V0 128
#define AIM_U1 423
#define AIM_V1 159
#endif
typedef unsigned long long u64;
typedef struct {unsigned short u,v;unsigned pad;unsigned short x,y;unsigned z;} Corner;
typedef struct {unsigned vif[4];u64 tag[2],primitive,texture,texture_register,color;Corner corners[2];} Target;
extern Target gAimingTarget[2];extern u64 (*gulClutData)[4],sprt_tex0;
extern void sceVu0FTOI4Vector(int*,float*);
void InitAimingTarget(void) {
 float value[4];int integer[4],i;Target *target=gAimingTarget;
 u64 tex=(sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[110][0]>>6)<<37);
 for(i=1;i>=0;i--,target++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: no VIF quadword or GIF tag (SetAimingTarget records the words after them) */
#else
  target->vif[0]=0x11000000;target->vif[1]=0;target->vif[2]=0;target->vif[3]=0x50000005;
  target->tag[0]=0x8400000000008001ULL;target->tag[1]=0x53531079;
#endif
  target->primitive=5;target->texture=tex;target->texture_register=790;
  value[0]=AIM_U0;value[1]=AIM_V0;value[2]=AIM_U1;value[3]=AIM_V1;
  sceVu0FTOI4Vector(integer,value);
  target->corners[0].u=integer[0];target->corners[0].v=integer[1];target->corners[1].u=integer[2];target->corners[1].v=integer[3];
  target->color=0x180808080ULL;
  value[0]=2032;value[1]=2060;value[2]=2064;value[3]=2076;
  sceVu0FTOI4Vector(integer,value);
  target->corners[0].x=integer[0];target->corners[0].y=integer[1];target->corners[1].x=integer[2];target->corners[1].y=integer[3];
  target->corners[0].z=65535;target->corners[1].z=65535;
 }
}
