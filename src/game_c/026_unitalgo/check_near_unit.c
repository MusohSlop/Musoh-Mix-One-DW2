#include "ee_macros.h"
#include "026_unitalgo.h"

static inline float WrapAngle(float a){float r;if(a>3.1415927410125732f)r=a-6.2831854820251465f;else if(a<=-3.1415927410125732f)r=a+6.2831854820251465f;else r=a;return r;}
static inline float DistB(Unit*u,const float*b){float x=u->pos[0]-b[0],y=u->pos[1]-b[1],z=u->pos[2]-b[2];return x*x+y*y+z*z;}
static inline float DistC(Unit*u,Unit*t){float x=u->pos[0]-t->pos[0],y=u->pos[1]-t->pos[1],z=u->pos[2]-t->pos[2];return x*x+y*y+z*z;}
static inline float DistanceXZ(float ax,float az,float bx,float bz){float x=ax-bx,z=az-bz;return x*x+z*z;}
int check_near_unit(Unit*unit,Units*ownGroup,int targetGroup){
 Units*enemy=&unit_group[targetGroup];Unit*target;int longRange=0,selected=9,result,i;
 float nearest,angle,dx,dy,dz,distance;
 unsigned char kind = unit->kind;
 switch(kind){case 2:nearest=36000000.0f;longRange=1;break;case 3:nearest=36000000.0f;longRange=1;break;default:nearest=360000.0f;longRange=0;}
 result=2;
 target=enemy->unit;
 for(i=0;i<9;i++,target++){
  if(!target->dead||target->visible){
   if(!get_direction(&angle,unit->pos,target->pos)){
    angle=unit->desiredHeading-angle;
    if(sdk_abs(WrapAngle(angle))<0.7853981852531433f){dx=unit->pos[0]-target->pos[0];dy=unit->pos[1]-target->pos[1];dz=unit->pos[2]-target->pos[2];distance=dx*dx+dy*dy+dz*dz;if(distance<=nearest){nearest=distance;selected=i;result=1;}}
   }else{selected=i;nearest=0;result=1;break;}
  }
 }
 if(result==1){
  target=&enemy->unit[selected];
  if((dx=unit->pos[0]-target->pos[0],dz=unit->pos[2]-target->pos[2],distance=dx*dx+dz*dz)>25000000.0f){int mask=unit->speed==1?0x26:0x16;if(mask&CollisionDetectUnitLine(unit->pos,target->pos,longRange))result=3;}
 }
 if(result!=3&&unit->index){
  {Unit*units=ownGroup->unit;
  for(i=0;i<9;i++,units++){
   if(!units->dead&&unit->index!=i){
    if(!get_direction(&angle,unit->pos,units->pos)){
     angle=unit->desiredHeading-angle;
     if(sdk_abs(WrapAngle(angle))<1.2217305898666382f){
      dx=unit->pos[0]-units->pos[0];dy=unit->pos[1]-units->pos[1];dz=unit->pos[2]-units->pos[2];distance=dx*dx+dy*dy+dz*dz;
      if((sdk_abs(WrapAngle(angle))<0.7853981852531433f||distance<=150.0f)&&distance<=nearest){result=0;break;}
     }
    }else{result=0;break;}
   }
  }
 }}
 if(result==1||result==3){unit->target=selected;unit->enemy=targetGroup;}
 else if (result == 0) {
  unsigned char leader = enemy->leader;
  unit->enemy = targetGroup;
  unit->target = leader;
 }
 if(result==2){
  int found,index;
  if(unit->target==9){if(!unit->index)unit->target=0;else if(unit->index&1)unit->target=unit->index+1;else unit->target=unit->index-1;}
  index=unit->target;
  found=0;
  target=&enemy->unit[index];
  if(index!=0&&(!target->dead||target->visible))found=1;
  else{
   selected=index;
   for(i=0;i<9;i++){
    selected%=9;
    {Unit*t=&enemy->unit[selected];
    if(!t->dead&&t->visible){unit->target=selected;found=1;break;}}
    selected++;
   }
  }
  if(found){target=&enemy->unit[unit->target];if((dx=unit->pos[0]-target->pos[0],dz=unit->pos[2]-target->pos[2],distance=dx*dx+dz*dz)>25000000.0f){found=unit->speed==1?0x26:0x16;if(found&CollisionDetectUnitLine(unit->pos,target->pos,longRange))result=3;}}
 }
 return result;
}
