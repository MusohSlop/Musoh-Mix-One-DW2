#include "ee_macros.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the horse's frame (021_frame.h Frame: its motion at 0x58) */
typedef struct Object{unsigned char p[__SIZEOF_POINTER__ == 8 ? 0x58 : 0x3c];unsigned short kind;}Object;
#else
typedef struct Object{unsigned char p[0x3c];unsigned short kind;}Object;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float x,z;unsigned char p[12],active,p1[5],state,p2[85]; void *dw2_p70;unsigned int*status;unsigned char p3[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84;Object*object;unsigned char p4[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p4_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_p4_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p4_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p4_1a0[76];short dx,dz;}Unit;
#else
typedef struct Unit{float x,z;unsigned char p[12],active,p1[5],state,p2[0x59];unsigned int*status;unsigned char p3[16];Object*object;unsigned char p4[0x160];short dx,dz;}Unit;
#endif
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir;}Group;
extern unsigned char block_data[80][80];extern int fptosi(float),reach_pos_unit(Unit*,float*);extern void move_to_target_org(Unit*,float*,int),rotate_direction_unit(Unit*,float);
static __inline__ float normalize(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
void stop_cavarly(Unit*u,void*unused,Group*g){float position[4],angle;signed char cell[2];int speed,stopped;if(u->status[0]&0x08000000){if(u->state==0||u->state==4||u->state==5){if(!u->active){position[0]=g->target[0];position[2]=g->target[1];}else{position[0]=u->x;position[2]=u->z;}u->dz=0;u->dx=0;angle=normalize(ee_div_s(g->dir*45.0f*3.1415927410125732f,180.0f));speed=2;stopped=0;cell[0]=fptosi(position[0])/1000;cell[1]=fptosi(position[2])/1000;if(block_data[cell[0]][cell[1]]&0x82)speed=1;if(!reach_pos_unit(u,position))move_to_target_org(u,position,speed);else stopped=1;if(stopped){if(u->status[0]&0x08000000){if(u->object->kind<7)rotate_direction_unit(u,angle);}else rotate_direction_unit(u,angle);}}}}
