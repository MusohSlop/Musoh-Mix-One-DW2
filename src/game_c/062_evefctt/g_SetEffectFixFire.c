#include "029_effect.h"
typedef struct {Vector position;char *object[2];unsigned short counter;} Fire;
extern float *_pfPos[2];
extern u64 FIRE1_TEX;
extern void _ControlSheetFire(Sheet*),_ControlEffectFireSmoke(Sheet*);
void g_SetEffectFixFire(Fire *fire){
 Sheet *sheet;unsigned short counter;float size;
 float direction[4];
 direction[0]=0.0f;direction[1]=0.0f;direction[2]=0.0f;direction[3]=1.0f;
 _pfPos[0]=(float*)(fire->object[0]+48);
 fire->position.v[1]-=80.0f;
 _pfPos[1]=(float*)(fire->object[1]+48);
 counter=fire->counter;
 sheet=getList(2);
 if(sheet){
  set_sheet_obj(sheet,&fire->position,60.0f,60.0f,FIRE1_TEX,255);
  sheet->update=_ControlSheetFire;sheet->state[6]=counter;
  sheet->state[13]=2;sheet->state[15]=32;
  sheet->rotation.v[0]=0;sheet->rotation.v[1]=0;sheet->rotation.v[2]=0;
  sheet->state[10]=0;sheet->state[11]=0;sheet->state[12]=32;sheet->state[14]=0;
  sheet->state[7]=0;sheet->scale[0]=0;sheet->scale[1]=0;sheet->state[16]=32;
 }
 counter=fire->counter;sheet=getList(2);
 if(sheet){
  size=(float)rand()*4.656612873077392578125e-10f*20.0f+40.0f;
  fire->position.v[1]-=30.0f;
  set_sheet_obj(sheet,&fire->position,size,size,SMOKE1_TEX,128);
  ee_copy16(&sheet->anchor,&fire->position);
  sheet->update=_ControlEffectFireSmoke;sheet->state[0]=3;sheet->state[6]=counter;
  sheet->state[13]=2;sheet->state[15]=32;
  sheet->rotation.v[0]=0;sheet->rotation.v[1]=0;sheet->rotation.v[2]=0;
  sheet->state[10]=32;sheet->state[11]=0;sheet->state[12]=32;sheet->state[14]=0;sheet->state[16]=32;
 }
}
