#include "ee_macros.h"
typedef struct {float x,y,z,w;} Position;
typedef struct {unsigned char pad0[0x14],index,pad15,kind,state,pad18[4],disabled,pad1d[0x77];float direction;unsigned char pad98[0x108];Position position;unsigned char rest[0xa0];} Unit;
extern int get_direction(float *,Position *,Position *);
#define DistanceSquared(a,b) (((a)->x-(b)->x)*((a)->x-(b)->x)+((a)->y-(b)->y)*((a)->y-(b)->y)+((a)->z-(b)->z)*((a)->z-(b)->z))
static __inline__ float WrapAngle(float angle){float wrapped;if(angle>3.1415927410125732f)wrapped=angle-6.2831854820251465f;else if(angle<=-3.1415927410125732f)wrapped=angle+6.2831854820251465f;else wrapped=angle;return wrapped;}
static __inline__ float AbsAngle(float value){return sdk_abs(value);}
int check_obstacle_unit(Unit *unit,Unit *base,Position *target){int result=0,i;float distance,limit,angles[2];
 if(unit->index && unit->state==6){Unit *units;
  units=base;distance=DistanceSquared(&unit->position,target);limit=0.7853981852531433f;if((unsigned)(unit->kind-2)<2)limit=0.1745329350233078f;
  i=0;do {if(!units->disabled && unit->index!=i){
   if(get_direction(angles,&unit->position,&units->position)){result=1;break;}
   angles[0]=unit->direction-angles[0];
   if(AbsAngle(WrapAngle(angles[0]))<1.2217305898666382f){
    float other_distance=DistanceSquared(&unit->position,&units->position);
    if((AbsAngle(WrapAngle(angles[0]))<limit||other_distance<=150.0f)&&other_distance<=distance){result=1;break;}
   }
  }
  units++;i++;}while(i<9);
 }
 return result;
}
