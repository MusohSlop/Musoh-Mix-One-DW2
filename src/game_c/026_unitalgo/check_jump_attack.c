#include "ee_macros.h"
typedef struct __attribute__((aligned(16))) {float v[4];}Vector;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit {
 unsigned char pad0[0x14],role,pad15[2],side,pad18[9],status,pad22[2],character,pad25[0x40-0x25];
 float desired;unsigned char pad44[44]; void *dw2_p70;unsigned *attribute;unsigned char pad78[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88;short motion;unsigned char pad8e[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad8e_90[4];float yaw;unsigned char pad98[120]; void *dw2_p110[3]; unsigned char dw2_pad98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad98_120[128];Vector position;unsigned char pad1b0[0x30],effects,pad1e1[3];unsigned state;unsigned char pad1e8[4];short dx,dz;
} Unit;
#else
typedef struct Unit {
 unsigned char pad0[0x14],role,pad15[2],side,pad18[9],status,pad22[2],character,pad25[0x40-0x25];
 float desired;unsigned char pad44[0x74-0x44];unsigned *attribute;unsigned char pad78[0x8c-0x78];short motion;unsigned char pad8e[6];float yaw;unsigned char pad98[0x1a0-0x98];Vector position;unsigned char pad1b0[0x30],effects,pad1e1[3];unsigned state;unsigned char pad1e8[4];short dx,dz;
} Unit;
#endif
extern unsigned short available_flag[2][8];
extern int get_direction(float*,Vector*,Vector*),fptosi(float);
static inline float NormalizeAngle(float angle){if(angle>3.1415927410125732f)return angle-6.2831854820251465f;if(angle<=-3.1415927410125732f)return angle+6.2831854820251465f;return angle;}
int check_jump_attack(void*unused,Unit*unit,Unit*target){
 float aim_angle, bearing;
 int mode,result;
 if(unit->role==0 || unit->side!=6)mode=0;else mode=1;
 result=0;
 if(unit->effects && !(*target->attribute&0x2020) && unit->position.v[1]-target->position.v[1]>=80.0f && (available_flag[mode][unit->character]&0x400)){
  Vector *targetPos=&target->position;
  result=1;
  if(unit->motion<128){
   Vector *unitPos=&unit->position;
   unit->state|=0x4000;
   if(!get_direction(&aim_angle,unitPos,targetPos)){unit->status|=0x80;unit->desired=aim_angle;}
   if(get_direction(&bearing,unitPos,targetPos))bearing=0.0f;
   else{
    bearing-=unit->yaw;bearing=sdk_abs(NormalizeAngle(bearing));
   }
   if(bearing<1.5707963705062866f || !(*unit->attribute&0x80)){
    unit->dx=fptosi(targetPos->v[0]-unit->position.v[0]);
    unit->dz=fptosi(targetPos->v[2]-unit->position.v[2]);
   }
  }
  if(*unit->attribute&8)unit->state|=0x8020;
 }
 return result;
}
