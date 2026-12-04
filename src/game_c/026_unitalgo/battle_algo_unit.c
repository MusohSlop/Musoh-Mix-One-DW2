#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "region.h"
typedef unsigned char B;typedef unsigned short H;typedef unsigned int U;
typedef struct Vec {float x,y,z,w;} Vec;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 B pad0[20];B special,pad15,kind,weapon;B pad18[8];B range,flags,pad22,skill,attack;B pad25[13];H timer;B pad34[8];float distance,desiredAngle;B pad44[8];B moveMode,pad4d[3];float frame;B pad54[28]; void *dw2_p70;U*motionFlags;B pad78[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88;short motionId;B pad8e[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); B dw2_pad8e_90[4];float angle;B pad98[120]; void *dw2_p110[3]; B dw2_pad98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); B dw2_pad98_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Vec position;B pad1b0[48],effects,pad1e1[3];U control;B pad1e8[4];short dx,dz;B pad1f0[12]; void *dw2_p1fc;short guardTimer;B tail[26]; void *dw2_p21c; B dw2_tail_220[48];
} Unit;
#else
typedef struct Unit {
 B pad0[20];B special,pad15,kind,weapon;B pad18[8];B range,flags,pad22,skill,attack;B pad25[13];H timer;B pad34[8];float distance,desiredAngle;B pad44[8];B moveMode,pad4d[3];float frame;B pad54[32];U*motionFlags;B pad78[20];short motionId;B pad8e[6];float angle;B pad98[264];Vec position;B pad1b0[48],effects,pad1e1[3];U control;B pad1e8[4];short dx,dz;B pad1f0[16];short guardTimer;B tail[78];
} Unit;
#endif
extern H available_flag[2][8];
#if DW2_REGION >= DW2_REGION_US
/* US: check_jump_attack is gone; this is its test (mounted + elevated + attack allows a jump). */
static __inline__ int JumpAttack(Unit*u,Unit*t){int mode,result;if(!u->special||MOD_AI_TYPE(u->weapon)!=6)mode=0;else mode=1;result=0;if(u->effects&&!(*t->motionFlags&0x2020)&&u->position.y-t->position.y>=80.0f&&(available_flag[mode][u->attack]&0x400))result=1;return result;}
#endif
extern void move_to_target_org(Unit*,Vec*,int),set_now_range(Unit*),battle_algo_unit_renkei(void*,Unit*,Unit*),battle_algo_unit_range_over(void*,Unit*,Unit*),shift_move_90_same_dir(Unit*),battle_algo_unit_range1_attack(void*,Unit*,Unit*),battle_algo_unit_range1(void*,Unit*,Unit*);
extern int get_direction(float*,Vec*,Vec*),fptosi(float),check_obstacle_unit(Unit*,void*,Vec*),check_battle_guard(void*,Unit*,Unit*),rand(void);
static __inline__ float AngleAbs(float angle){
 if(angle>3.1415927410125732f)angle-=6.2831854820251465f;
 else if(angle<=-3.1415927410125732f)angle+=6.2831854820251465f;
 return sdk_abs(angle);
}
static __inline__ float WrappedAbs(float angle){
 float wrapped;if(angle>3.1415927410125732f)wrapped=angle-6.2831854820251465f;
 else if(angle<=-3.1415927410125732f)wrapped=angle+6.2831854820251465f;else wrapped=angle;
 return sdk_abs(wrapped);
}
static __inline__ int IsSpecial(Unit*u){int r=1;if(!u->special||MOD_AI_TYPE(u->weapon)!=6)r=0;return r;}
static __inline__ void MoveToward(Unit*u,Vec*target){
 float angle;
 if(get_direction(&angle,&u->position,target))angle=0.0f;
 else {angle-=u->angle;angle=WrappedAbs(angle);}
 if(angle<1.5707963705062866f||!(*u->motionFlags&0x80)){
  u->dx=fptosi(target->x-u->position.x);u->dz=fptosi(target->z-u->position.z);
 }
}
static __inline__ void FaceAndMove(Unit*u,Vec*target){
 if(u->motionId<128){
  float angle;u->control|=0x4000;
  if(!get_direction(&angle,&u->position,target)){u->flags|=0x80;u->desiredAngle=angle;}
  MoveToward(u,target);
 }
}
void battle_algo_unit(void*group,Unit*u,void*obstacles,Unit*target){
 float delta;int timer;
 set_now_range(u);delta=u->desiredAngle-u->angle;
 if(*u->motionFlags&0x20){
  FaceAndMove(u,&target->position);
  if(u->motionId==12&&u->frame>=0.0f)u->control|=0x401;
  return;
 }
 if(u->motionId>=128){battle_algo_unit_renkei(group,u,target);return;}
 if(delta>3.1415927410125732f)delta-=6.2831854820251465f;
 else if(delta<=-3.1415927410125732f)delta+=6.2831854820251465f;
 delta=sdk_abs(delta);
 if(delta>0.7853981852531433f){{Vec *moveTarget=&target->position;float angle;
 if(get_direction(&angle,&u->position,moveTarget))angle=0.0f;
 else{angle-=u->angle;angle=WrappedAbs(angle);}
 if(angle<1.5707963705062866f||!(*u->motionFlags&0x80)){
 u->dx=fptosi(moveTarget->x-u->position.x);u->dz=fptosi(moveTarget->z-u->position.z);
 }}return;}
 if(u->range==4){battle_algo_unit_range_over(group,u,target);return;}
 if(check_obstacle_unit(u,obstacles,&target->position)){
  float angle;
  if(u->kind!=2&&u->kind!=3){if(u->range<3||(u->special&&MOD_AI_TYPE(u->weapon)==6))u->control|=0x14000;else u->control|=0x4000;}
  else if(u->range<2)u->control|=0x14000;else u->control|=0x4000;
  if(!get_direction(&angle,&u->position,&target->position)){u->flags|=0x80;u->desiredAngle=angle;}
  shift_move_90_same_dir(u);return;
 }
 if(u->range==3){
  int special;int allow;U flags;
  if(!u->special||MOD_AI_TYPE(u->weapon)!=6)special=0;else special=1;
  move_to_target_org(u,&target->position,target->moveMode);
  if((u->special&&MOD_AI_TYPE(u->weapon)==6))u->control|=0x14000;
  flags=*target->motionFlags;allow=1;
  if(flags&0x2000)allow=0;else if(MOD_AI_TYPE(u->weapon)>=4&&(flags&0x800))allow=0;
  if(allow&&!(u->flags&1)&&(available_flag[special][u->attack]&0x200)&&u->distance<250000.0f&&u->guardTimer>=120){u->flags|=1;u->control|=0x401;}
  return;
 }
 if(u->flags&2){
  if(!u->timer)u->flags&=0xfd;else{timer=u->timer-8;if(timer<0)timer=0;u->timer=timer;}
  return;
 }
 if(check_battle_guard(group,u,target)){u->control|=0x14000;return;}
 if(!u->timer){
  if(u->flags&0x70){
#if DW2_REGION >= DW2_REGION_US
 /* US: turn and move first; the close range test asks for a jump attack instead of a downed target */
 FaceAndMove(u,&target->position);
 {
  float x=u->position.x-target->position.x;float z=u->position.z-target->position.z;
  if(u->range<2||(x*x+z*z<40000.0f&&JumpAttack(u,target))){battle_algo_unit_range1_attack(group,u,target);return;}
  if(u->range!=2)return;
 }
#else
 {
  float x=u->position.x-target->position.x;float z=u->position.z-target->position.z;
  if(u->range<2||((*target->motionFlags&0x8000000)&&x*x+z*z<40000.0f)){battle_algo_unit_range1_attack(group,u,target);return;}
  if(u->range!=2)return;
 }
 FaceAndMove(u,&target->position);
#endif
 if((u->special&&MOD_AI_TYPE(u->weapon)==6))u->control|=0x14000;
  }else battle_algo_unit_range1(group,u,target);
 }else{
  int special;
  timer=u->timer-8;
  if(timer<0)timer=0;u->timer=timer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* AGGRESSIVE AI (0x2372f0): the control word is 1 and the wait, not what it was and the wait */
  if(MOD_ON(AGGRESSIVE_AI))u->control=0x14001;else
#endif
  u->control|=0x14000;if(!u->special||MOD_AI_TYPE(u->weapon)!=6)special=0;else special=1;
  if(u->motionId<128){
   u->flags|=0x80;shift_move_90_same_dir(u);
   if(!u->timer){
    if(MOD_AI_TYPE(u->weapon)<5){u->timer=0;u->flags&=0xfd;}
    else{int random;u->flags|=2;random=rand();u->timer=((10-u->skill)*15+random%40)/(special+1);}
   }
  }
  return;
 }
}
