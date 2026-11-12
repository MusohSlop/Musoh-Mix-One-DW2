#include "ee_macros.h"
typedef unsigned int Q __attribute__((mode(TI)));
typedef union Vector { Q value; float component[4]; } Vector;
typedef struct Unit Unit;
typedef struct Motion Motion;
struct Motion {
 unsigned char first[0x38];
 Motion *horse;
 unsigned char reserved3c[4];
 Vector rotation;
 Vector position;
 unsigned char reserved60[0xf0];
 Vector previousPosition;
 Vector currentPosition;
 unsigned char reserved170[0x20];
 unsigned char special;
 unsigned char reserved191[0x5f];
 Unit *owner;
 int active;
 unsigned char reserved1f8[6];
 unsigned short kind;
};
struct Unit {
 unsigned char first[0x16];
 unsigned char state;
 unsigned char reserved17[0x13];
 unsigned char horseType;
 unsigned char reserved2b[0x25];
 Motion motion;
};
extern Motion *gHorseInfoTop;
extern int gGameMode;
extern void set_motion(int,Motion*,float);
int RideHorse(Unit *unit,Motion *horse){
 Motion *motion=&unit->motion;
 if(motion->horse)return 1;
 if(!horse){
  Motion *candidate=gHorseInfoTop;
  int available=64,index;
  for(index=0;index<64;index++,candidate++){
   if(!candidate->active)available=index;
   if(candidate->owner==unit)break;
  }
  if(index>=64){
   if(available!=64){
   horse=gHorseInfoTop+available;
   horse->kind=unit->horseType%10U;
   ee_copy16(&horse->currentPosition,&motion->previousPosition);
   ee_copy16(&horse->previousPosition,&motion->previousPosition);
   ee_copy16(&horse->position,&motion->position);
   ee_copy16(&horse->rotation,&motion->rotation);
   }
  }else horse=candidate;
 }else if(horse->owner)horse=0;
 if(horse){
 motion->horse=horse;
 if(!motion->special && (!(gGameMode&6)||(gGameMode&16))){
  set_motion(81,motion,0.0f);
  ee_copy16(&horse->position,&motion->position);
  ee_copy16(&horse->rotation,&motion->rotation);
 }
 horse->owner=unit;horse->active=1;unit->state=4;
 return 1;
 }
 return 0;
}
