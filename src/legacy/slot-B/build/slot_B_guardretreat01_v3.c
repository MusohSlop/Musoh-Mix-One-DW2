#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct Meta{unsigned char p[0x10],kind,p1,behavior;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir,p1,x,z,p2[8];short timer;unsigned char p3[7],state,p4,mode,p5[2],speed,p6[0x15];DW2_REL32(Meta) meta;}Group;
#else
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir,p1,x,z,p2[8];short timer;unsigned char p3[7],state,p4,mode,p5[2],speed,p6[0x15];Meta*meta;}Group;
#endif
extern int check_base_pos(Group*),get_move_target(Group*,float*,int),check_near_group_detour(Group*,int,unsigned char*,unsigned char*,int,float);extern void move_base(Group*,unsigned char*,int),move_to_target(Group*,int);
static __inline__ float normalize(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void guard_algo_retreat(Group*g,int side){unsigned char out[2];g->timer-=4;if(check_base_pos(g)){float range;g->angle=normalize(g->dir*45.0f*3.1415927410125732f/180.0f);range=9000000.0f;if(DW2_REL(g->meta)->behavior==8)range=2250000.0f;if(check_near_group_detour(g,side,&g->mode,out,0,range)&&out[0]==255){g->timer=0;g->state=1;}}else if(DW2_REL(g->meta)->behavior!=4){if(!get_move_target(g,g->target,0)){move_base(g,&g->x,0);g->timer=0;g->state=0;}else move_to_target(g,g->speed);}if(g->timer<=0){g->timer=0;g->state=0;}}
#else
void guard_algo_retreat(Group*g,int side){unsigned char out[2];g->timer-=4;if(check_base_pos(g)){float range;g->angle=normalize(g->dir*45.0f*3.1415927410125732f/180.0f);range=9000000.0f;if(g->meta->behavior==8)range=2250000.0f;if(check_near_group_detour(g,side,&g->mode,out,0,range)&&out[0]==255){g->timer=0;g->state=1;}}else if(g->meta->behavior!=4){if(!get_move_target(g,g->target,0)){move_base(g,&g->x,0);g->timer=0;g->state=0;}else move_to_target(g,g->speed);}if(g->timer<=0){g->timer=0;g->state=0;}}
#endif
