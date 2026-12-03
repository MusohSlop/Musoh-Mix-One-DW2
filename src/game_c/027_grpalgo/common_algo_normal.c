#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif
struct Def493{unsigned char pad[5],home,pad6[10],kind,pad17,behavior,pad19[2],parent,pad22[2];unsigned short delay;unsigned char tail[6];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group493{float pos[2],prev[2],target[2],angle;unsigned char dir,pad29,x,z,pad32[2],destX,destZ,nextX,nextZ,count,pad39;short timer,hp,current,max;unsigned char side,state,arrived,mode,pad52,pad53,speed,detour,targetId,dead,pad58[16],retarget,pad75;DW2_REL32(struct Def493) meta;};
#else
struct Group493{float pos[2],prev[2],target[2],angle;unsigned char dir,pad29,x,z,pad32[2],destX,destZ,nextX,nextZ,count,pad39;short timer,hp,current,max;unsigned char side,state,arrived,mode,pad52,pad53,speed,detour,targetId,dead,pad58[16],retarget,pad75;struct Def493*meta;};
#endif
struct Main493{char pad[0x3e64];int time;};
extern struct Main493 maindata;extern struct Group493 group_info[2][255];extern unsigned char field_wall_data[33][33];
extern int check_base_pos(struct Group493*),get_move_target(struct Group493*,float*,int),check_near_group_detour(struct Group493*,int,unsigned char*,unsigned char*,int,float),check_can_move_base_supgene(struct Group493*,int,int);
extern int move_base(struct Group493*,unsigned char*,int),move_to_target(struct Group493*,int);
static __inline__ float Normalize493(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
static __inline__ float Range494(struct Def493*d){if(d->behavior==8)return 2250000.0f;else if((unsigned)(d->kind-1)<2||d->behavior==5||d->behavior==7)return 9000000.0f;return 64000000.0f;}
void common_algo_normal(struct Group493*g,int side){
 unsigned char out[2];float range;
 if(check_base_pos(g)){
  g->angle=Normalize493(g->dir*45.0f*3.1415927410125732f/180.0f);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(maindata.time>=DW2_REL(g->meta)->delay*FR(60)){
#else
  if(maindata.time>=g->meta->delay*FR(60)){
#endif
   if(check_can_move_base_supgene(g,side,0)){
    move_base(g,&g->nextX,0);
    if(g->detour){
     if(field_wall_data[g->destX*2+1][g->destZ*2+1]&8){int speed=group_info[side][g->targetId].speed;g->detour=0;g->speed=speed;}
    }else if(g->retarget){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     if(field_wall_data[g->destX*2+1][g->destZ*2+1]&8){g->retarget=0;if(group_info[side][DW2_REL(g->meta)->parent].speed&1)g->speed=2;else g->speed=1;}
#else
     if(field_wall_data[g->destX*2+1][g->destZ*2+1]&8){g->retarget=0;if(group_info[side][g->meta->parent].speed&1)g->speed=2;else g->speed=1;}
#endif
    }
   }
  }
 }else{
  if(get_move_target(g,g->target,0)){
   move_to_target(g,g->speed);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(!g->arrived&&DW2_REL(g->meta)->home>>4==g->x&&(DW2_REL(g->meta)->home&15)==g->z)g->arrived=1;
#else
   if(!g->arrived&&g->meta->home>>4==g->x&&(g->meta->home&15)==g->z)g->arrived=1;
#endif
  }else move_base(g,&g->x,0);
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 range=Range494(DW2_REL(g->meta));
#else
 range=Range494(g->meta);
#endif
 if(check_near_group_detour(g,side,&g->mode,out,0,range)){
  if(out[0]==255)g->state=1;
  else if(!g->detour){g->targetId=out[0];g->detour=1;}
 }
 if(g->detour){if(group_info[side][g->targetId].dead){g->detour=0;g->targetId=255;}}
}
