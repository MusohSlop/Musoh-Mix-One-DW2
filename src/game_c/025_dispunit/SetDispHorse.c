#include "ee_macros.h"
typedef unsigned int U;
typedef struct Unit Unit;typedef struct Model Model;
typedef struct Coord {char pad[136];void *parent;} Coord;
struct Unit {float frame;char pad0[44];void *motion;Model *display;char pad1[12];float heading;char pad2[8];float x,y,z;char pad3[24];U *status;char pad4[280];unsigned char visible;char pad5[95];Unit *rider;char pad6[10];short horseId;};
struct Model {char pad0[8];void *owner;Coord *coord;char pad1[8];Unit *unit;char pad2[10];signed char visible;unsigned char mode;char tail[8632];};
typedef struct {char pad[496];Unit *rider;char pad2[10];short horseId;} Horse;
typedef struct {char data[32];} HorseModel;
extern Model *gDData;extern int gMaxDispCnt;extern U gGameMode;extern HorseModel gModelHorse[2];
extern void set_draw_model(Model*,HorseModel*,Unit*,int);
extern void GetRootTrans(float,void*,float*);
Model *SetDispHorse(Horse *owner){
 Unit *unit;
 int i,freeSlot=28+gMaxDispCnt,count=gMaxDispCnt;
 Model *model=gDData+28,*base=gDData;
 unit=(Unit*)owner;
 i=28;
 goto slot_test;
 do {
 i++; model++;
 slot_test:
 if(i>=28+count)break;
 if(!model->visible){
  if(freeSlot==28+count)freeSlot=i;
 }
 else if(model->unit==unit)goto found;
 } while(1);
 if(freeSlot==28+count){model=0;goto found;}
 model=base+freeSlot;
 model->visible=1;model->owner=owner;model->unit=unit;
 unit->visible=1;unit->display=model;
 {
  short kind=owner->horseId/5;
  int variation=owner->horseId%5;
  set_draw_model(model,gModelHorse+(short)(kind%2),unit,variation);
 }
 if((gGameMode&0x12)!=2 && unit->frame<0)unit->frame=0;
 model->mode=0;
 {
  float root[4],sine,cosine;
  float x,z,dx,dz;
  float frame=unit->frame;
  GetRootTrans(frame,unit->motion,root);
  ee_vu0_sincos(unit->heading,&sine,&cosine);
  dz=root[2]*cosine-root[0]*sine;
  dx=root[2]*sine+root[0]*cosine;
  z=unit->z+dz;x=unit->x+dx;
  unit->z=z;unit->x=x;
 }
 found:
 if(model){
  Unit *rider=owner->rider;
  if(rider && ((gGameMode&0x12)==2 || (*rider->status&0x08000000))){
   int i;Model *other=gDData;
   for(i=0;i<28;i++,other++){
    if(other->owner==rider){other->coord->parent=(char*)model->coord+2880;break;}
   }
  }
 }
 return model;
}
