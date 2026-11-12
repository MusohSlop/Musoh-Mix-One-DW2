/* Draft from legacy slot-C C233 fix_fire_vector.c (self-contained layout). */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 packed;float v[4];} Vector;
typedef struct {Vector position;char *object[2];unsigned short counter;} Fire;
typedef struct Sheet {char prefix[0x1b0];float rotation[4];char pad1[0x20];float field1e0,field1e4;char pad2[8];unsigned short kind;char pad3[10];unsigned short counter,phase;char pad4[4];unsigned short u0,v0,u1,texture,v1,u2,v2;char pad5[14];Vector position;char pad6[48];void (*exec)();} Sheet;
extern float *_pfPos[2];
extern u64 FIRE1_TEX,SMOKE1_TEX;
extern Sheet *getList(int);
extern int rand(void);
extern void set_sheet_obj(Sheet*,float*,u64,unsigned short,float,float);
extern void _ControlSheetFire(void),_ControlEffectFireSmoke(void);
void g_SetEffectFixFire(Fire *fire){
 Sheet *sheet;unsigned short counter;float size;
 float direction[4];
 direction[0]=0.0f;direction[1]=0.0f;direction[2]=0.0f;direction[3]=1.0f;
 _pfPos[1]=(float*)(fire->object[1]+48);
 fire->position.v[1]-=80.0f;
 _pfPos[0]=(float*)(fire->object[0]+48);
 counter=fire->counter;
 sheet=getList(2);
 if(sheet){
  set_sheet_obj(sheet,fire->position.v,FIRE1_TEX,255,60.0f,60.0f);
  sheet->exec=_ControlSheetFire;sheet->counter=counter;
  sheet->texture=2;sheet->u2=32;
  sheet->rotation[0]=0;sheet->rotation[1]=0;sheet->rotation[2]=0;
  sheet->u0=0;sheet->v0=0;sheet->u1=32;sheet->v1=0;
  sheet->phase=0;sheet->field1e0=0;sheet->field1e4=0;sheet->v2=32;
 }
 counter=fire->counter;sheet=getList(2);
 if(sheet){
  size=(float)rand()*4.656612873077392578125e-10f*20.0f+40.0f;
  fire->position.v[1]-=30.0f;
  set_sheet_obj(sheet,fire->position.v,SMOKE1_TEX,128,size,size);
  ee_copy16(&sheet->position,&fire->position);
  sheet->exec=_ControlEffectFireSmoke;sheet->kind=3;sheet->counter=counter;
  sheet->texture=2;sheet->u2=32;
  sheet->rotation[0]=0;sheet->rotation[1]=0;sheet->rotation[2]=0;
  sheet->u0=32;sheet->v0=0;sheet->u1=32;sheet->v1=0;sheet->v2=32;
 }
}
