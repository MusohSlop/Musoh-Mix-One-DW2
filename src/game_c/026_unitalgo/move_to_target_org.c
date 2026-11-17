/* First complete SDK-assisted body; only IEEE abs is reconstructed SDK assembly. */
#include "ee_macros.h"
typedef unsigned int U;
typedef struct { float v[4]; } Vector __attribute__((aligned(16)));
typedef struct {
    char prefix[0x16];
    unsigned char weapon, type;
    char gap18[2];
    unsigned char category, army;
    char gap1c[0x1a];
    unsigned short targetIndex;
    unsigned short targetHistory[2];
    char gap3c[0x10];
    unsigned char moveMode;
    char gap4d[0x27];
    U *status;
    char gap78[0x1c];
    float desiredHeading;
    char gap98[0x108];
    Vector position;
    char gap1b0[0x34];
    U state;
    char gap1e8[4];
    short moveX, moveZ;
    char gap1f0[0x60];
} Unit;
typedef struct {
    char prefix[0x13];
    unsigned char appear;
} GroupData;
typedef struct {
    char prefix[0x14dc];
    GroupData *data;
} Army;
extern Army *unit_group;
extern unsigned char field_wall_data[33][33];
extern void get_target_unit(const Vector *, const Vector *, Vector *, unsigned char,
                            unsigned short *, unsigned short *, unsigned char, int);
extern int fptosi(float);
extern int CollisionDetectUnitLine(const float *, const float *, int);
extern int CollisionDetectCobjUnit(const Vector *, const Vector *);
extern int get_direction(float *, const Vector *, const Vector *);
extern void shift_move_90_same_dir(Unit *);
static __inline__ float WrappedAbs(float x){float wrapped;if(x>3.1415927410125732f)wrapped=x-6.2831854820251465f;else if(x<=-3.1415927410125732f)wrapped=x+6.2831854820251465f;else wrapped=x;return sdk_abs(wrapped);}
static __inline__ float ApproximateLength(const Vector *v){float ax=sdk_abs(v->v[0]),az=sdk_abs(v->v[2]);if(ax<az)return ax+az-ax*0.5f;return ax+az-az*0.5f;}
void move_to_target_org(Unit *unit,const Vector *destination,unsigned char destinationId) {
 Vector target;
 unsigned char cell[2];
 Vector difference,probe;
 float angle;
 int mode,canMove;Vector *position;
 if (unit->category == 5) mode = 4;
 else mode = unit_group[unit->army].data->appear == 3 ? 4 : 0;
 get_target_unit(&unit->position, destination, &target, unit->moveMode,
                 &unit->targetIndex, unit->targetHistory, destinationId, mode);
 position=&unit->position;
 canMove=1;
 if(unit->weapon==4 && (*unit->status&0x08000000)){
  cell[0]=fptosi(destination->v[0])/5000;
  cell[1]=fptosi(destination->v[2])/5000;
  if ((field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] & 0x40) ||
      (CollisionDetectUnitLine(position->v, target.v, 0) & 8)) {
   unit->state|=0x8020;unit->moveX=0;unit->moveZ=0;canMove=0;
  }
 }
 if(canMove){
  float length;
  float currentX=unit->position.v[0],currentZ=unit->position.v[2];
  difference.v[0]=target.v[0]-currentX;
  difference.v[2]=target.v[2]-currentZ;
  difference.v[1]=0;difference.v[3]=1;
  length=ApproximateLength(&difference);
  if(length==0.0f){probe.v[0]=currentX;probe.v[2]=currentZ;}
  else{
   float distance=200.0f;
   if(*unit->status&0x100)distance=300.0f;
   probe.v[0]=ee_div_s(difference.v[0]*distance,length)+currentX;
   probe.v[2]=ee_div_s(difference.v[2]*distance,length)+currentZ;
  }
  if(CollisionDetectCobjUnit(position,&probe)){
   unit->state|=0x4000;shift_move_90_same_dir(unit);
  }else{
   const Vector *targetPosition=&target;
   if(get_direction(&angle,position,targetPosition))angle=0;
   else{angle-=unit->desiredHeading;angle=WrappedAbs(angle);}
   if(angle<1.5707963705062866f || !(*unit->status&0x80)){
    unit->moveX=fptosi(targetPosition->v[0]-unit->position.v[0]);
    unit->moveZ=fptosi(targetPosition->v[2]-unit->position.v[2]);
   }
  }
 }
}
