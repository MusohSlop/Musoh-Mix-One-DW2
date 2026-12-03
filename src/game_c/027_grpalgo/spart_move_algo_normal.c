#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif
typedef struct Meta{unsigned char pad[5],target,pad2[13],behavior;char pad3[4];unsigned short time;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{char pad[16];float target[2],angle;unsigned char direction,unused,from[2],pad2[4],dest[2],pad3[11],state,waiting,mode,pad4[2],speed,pad5[21];DW2_REL32(Meta) meta;}Group;
#else
typedef struct Group{char pad[16];float target[2],angle;unsigned char direction,unused,from[2],pad2[4],dest[2],pad3[11],state,waiting,mode,pad4[2],speed,pad5[21];Meta*meta;}Group;
#endif
extern struct {char pad[0x3e64];int time;} maindata;
extern int check_base_pos(Group*),get_move_target(Group*,float*,int),check_near_group_detour(Group*,int,unsigned char*,unsigned char*,int,float),check_field_cant_move(Group*,unsigned char*,int,int,int);
extern void move_base(Group*,unsigned char*,int);extern int move_to_target(Group*,int);
static __inline__ float normalize(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
void spart_move_algo_normal(Group*g,int side){unsigned char out[2];
 if(check_base_pos(g)){
  g->angle=normalize(g->direction*45.0f*3.1415927410125732f/180.0f);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(maindata.time<DW2_REL(g->meta)->time*FR(60))return;
#else
  if(maindata.time<g->meta->time*FR(60))return;
#endif
  if(!check_field_cant_move(g,g->dest,1,0,g->speed))move_base(g,g->dest,0);
  else if(check_near_group_detour(g,side,&g->mode,out,0,9000000.0f)&&out[0]==255)g->state=1;
 }else{
  if(get_move_target(g,g->target,0)){
   move_to_target(g,g->speed);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   if(!g->waiting&&DW2_REL(g->meta)->target>>4==g->from[0]&&(DW2_REL(g->meta)->target&15)==g->from[1]){g->waiting=1;DW2_REL(g->meta)->behavior=0;}
#else
   if(!g->waiting&&g->meta->target>>4==g->from[0]&&(g->meta->target&15)==g->from[1]){g->waiting=1;g->meta->behavior=0;}
#endif
  }else move_base(g,g->from,0);
 }
}
