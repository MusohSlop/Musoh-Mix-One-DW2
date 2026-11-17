#include "ee_macros.h"
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef struct {u32 flags;} UnitFlags;
typedef struct {char prefix[10];u8 packedFrame;} Animation;
typedef struct {char prefix[22];u16 flags;} UnitItem;
typedef struct Unit{
 char p00[0x14];u8 index,p15,mode,p17,targetUnit,targetGroup,p1a,kind,inactive,dying;char p1e[3];u8 flags;
 char p22[6];u8 weapon;char p29[3];u8 followRange;char p2d[15];float distance,targetAngle;char p44[8];u8 movement;char p4d[3];float frame;
 char p54[32];UnitFlags*behavior;char p78[4];Animation*animation;char p80[12];short motion;char p8e[6];float angle;char p98[8];float position[4];
 char pb0[0xf0];float referencePosition[4];char p1b0[0x30];u8 hidden;char p1e1[3];u32 action;char p1e8[4];short keyX,keyY;char p1f0[12];UnitItem*item;char p200[0x50];
}Unit;
typedef struct {Unit units[9];u8 side,leader;char tail[14];}UnitGroup;
extern UnitGroup*unit_group;
extern int get_direction(float*,const float*,const float*),CollisionDetectUnitLine(const float*,const float*,int);

static inline float WrapAngle(float a){if(a>3.1415927410125732f)a-=6.2831854820251465f;else if(a<=-3.1415927410125732f)a+=6.2831854820251465f;return a;}
static inline float Distance3(const float*a,const float*b){float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];return x*x+y*y+z*z;}
static inline float DistanceXZ(float ax,float az,float bx,float bz){float x=ax-bx,z=az-bz;return x*x+z*z;}
int check_near_unit(Unit*unit,UnitGroup*ownGroup,int targetGroup){
 UnitGroup*enemy=&unit_group[targetGroup];Unit*target;int longRange=0,selected=9,result,i;
 float nearest=360000.0f,angle;
 if(unit->mode==2){nearest=36000000.0f;longRange=1;}else if(unit->mode==3){nearest=36000000.0f;longRange=1;}else{nearest=360000.0f;longRange=0;}
 result=2;
 target=enemy->units;
 for(i=0;i<9;i++,target++){
  if(!target->inactive||target->dying){
   if(get_direction(&angle,unit->referencePosition,target->referencePosition)){selected=i;nearest=0;result=1;break;}
   angle=unit->angle-angle;
   if(sdk_abs(WrapAngle(angle))<0.7853981852531433f){float distance=Distance3(unit->referencePosition,target->referencePosition);if(distance<=nearest){nearest=distance;selected=i;result=1;}}
  }
 }
 if(result==1){
  target=&enemy->units[selected];
  if(DistanceXZ(unit->referencePosition[0],unit->referencePosition[2],target->referencePosition[0],target->referencePosition[2])>25000000.0f){int mask=unit->movement==1?0x26:0x16;if(CollisionDetectUnitLine(unit->referencePosition,target->referencePosition,longRange)&mask)result=3;}
 }
 if(result!=3&&unit->index){
  target=ownGroup->units;
  for(i=0;i<9;i++,target++){
   if(!target->inactive&&unit->index!=i){
    if(get_direction(&angle,unit->referencePosition,target->referencePosition)){result=0;break;}
    angle=unit->angle-angle;
    if(sdk_abs(WrapAngle(angle))<1.2217305898666382f){
     float distance=Distance3(unit->referencePosition,target->referencePosition);
     if((sdk_abs(WrapAngle(angle))<0.7853981852531433f||distance<=150.0f)&&distance<=nearest){result=0;break;}
    }
   }
  }
 }
 if(result==1||result==3){unit->targetUnit=selected;unit->targetGroup=targetGroup;}
 else if(result==0){unit->targetUnit=enemy->leader;unit->targetGroup=targetGroup;}
 if(result==2){
  int found=0,index=unit->targetUnit;
  if(index==9){if(!unit->index)unit->targetUnit=0;else if(unit->index&1)unit->targetUnit=unit->index+1;else unit->targetUnit=unit->index-1;index=unit->targetUnit;}
  target=&enemy->units[index];
  if(index!=0&&(!target->inactive||target->dying))found=1;
  else{
   selected=index%9;
   for(i=0;i<9;i++){
    target=&enemy->units[selected];
    if(!target->inactive&&target->dying){unit->targetUnit=selected;found=1;break;}
    selected++;selected%=9;
   }
  }
  if(found){target=&enemy->units[unit->targetUnit];if(DistanceXZ(unit->referencePosition[0],unit->referencePosition[2],target->referencePosition[0],target->referencePosition[2])>25000000.0f){int mask=unit->movement==1?0x26:0x16;if(CollisionDetectUnitLine(unit->referencePosition,target->referencePosition,longRange)&mask)result=3;}}
 }
 return result;
}
