#include "ee_macros.h"
typedef struct SnowVector {float v[4];} SnowVector __attribute__((aligned(16)));
typedef struct SnowMatrix {float m[4][4];} SnowMatrix __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct SnowSheet {unsigned char prefix[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_prefix10[0x150];SnowVector position;unsigned char gap170[0x86];unsigned short alpha;unsigned char gap1f8[6];unsigned short fade,shade,mode;unsigned char gap204[0x1c];SnowVector velocity;unsigned char gap230[0x20];float distance,fog_near,fog_far;} SnowSheet;
#else
typedef struct SnowSheet {unsigned char prefix[0x160];SnowVector position;unsigned char gap170[0x86];unsigned short alpha;unsigned char gap1f8[6];unsigned short fade,shade,mode;unsigned char gap204[0x1c];SnowVector velocity;unsigned char gap230[0x20];float distance,fog_near,fog_far;} SnowSheet;
#endif
extern SnowVector _arvObjPos[512],_arvObjOldDir[32],_arvObjNowDir[32];extern int _unDispFlag[64];
extern void _InitStgEfctObj(SnowSheet*,int),get_fog_param(float*,float*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int rand(void);extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern int rand(void);extern void *memset(void*,int,unsigned);
#endif
extern void sceVu0RotMatrix(SnowMatrix*,const SnowMatrix*,const SnowVector*),sceVu0ApplyMatrix(SnowVector*,const SnowMatrix*,const SnowVector*);
static inline void random_direction(SnowVector *out){
 SnowMatrix rotated,identity;SnowVector angles;
 float angle_min=-3.1415927410125732f;float angle_span=6.2831854820251465f;
  memset(&angles,0,16);
  {
   SnowVector basis={{0.577350378036499f,0.577350378036499f,0.577350378036499f,0.0f}};
   ee_unit_matrix(&identity);
   angles.v[0]=angle_min+(float)rand()*angle_span*4.656612873077392578125e-10f;
   angles.v[1]=angle_min+(float)rand()*angle_span*4.656612873077392578125e-10f;
   angles.v[2]=angle_min+(float)rand()*angle_span*4.656612873077392578125e-10f;
   sceVu0RotMatrix(&rotated,&identity,&angles);
   sceVu0ApplyMatrix(out,&rotated,&basis);
  }
}
void _SetAllSnowObjDir(void *unused,SnowVector *base,SnowVector *output){
 SnowVector delta,scaled,direction;
 SnowVector *old=_arvObjOldDir,*now=_arvObjNowDir;
 int count;
 for(count=31;count>=0;count--,old++,now++,output++){
  float length,weight,rate;
  ee_vsub_xyzw(&delta,now,old);
  length=ee_vu0_sqrt(delta.v[0]*delta.v[0]+delta.v[1]*delta.v[1]+delta.v[2]*delta.v[2]);
  weight=1.0f-length/1.5f;
  ee_vscale_xyz(&scaled,&delta,weight);
  ee_vscale_xyz(&direction,now,weight);
  ee_vadd_xyzw(&delta,&scaled,&direction);
  ee_copy16(old,now);
  random_direction(&direction);
  rate=0.10000000149011612f;
  ee_vscale_xyz(&scaled,&direction,(float)rand()*rate*4.656612873077392578125e-10f);
  ee_vadd_xyzw(now,&scaled,&delta);
  ee_vadd_xyzw(output,base,now);
 }
}
