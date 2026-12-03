#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef struct Meta{unsigned char p[6],cell;}Meta;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir,p1,x,z;unsigned char p2[6],active,p3[7];unsigned short flags;unsigned char p4[3],mode,p5[2],speed,p6[0x15];DW2_REL32(Meta) meta;}Group;
#else
typedef struct Group{unsigned char p[0x10];float target[2],angle;unsigned char dir,p1,x,z;unsigned char p2[6],active,p3[7];unsigned short flags;unsigned char p4[3],mode,p5[2],speed,p6[0x15];Meta*meta;}Group;
#endif
extern int check_base_pos(Group*),get_move_target(Group*,float*,int);extern void move_base(Group*,unsigned char*,int),move_to_target(Group*,int);
static __inline__ float normalize(float x){if(x>3.1415927410125732f)x-=6.2831854820251465f;else if(x<=-3.1415927410125732f)x+=6.2831854820251465f;return x;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void evacuate_algo(Group*g){unsigned char out[2];if(check_base_pos(g)){if((DW2_REL(g->meta)->cell>>4)==g->x&&(DW2_REL(g->meta)->cell&15)==g->z){g->flags=0;g->mode=255;g->active=0;}else{g->angle=normalize(g->dir*45.0f*3.1415927410125732f/180.0f);move_base(g,out,0);}}else if(!get_move_target(g,g->target,0))move_base(g,&g->x,0);else move_to_target(g,g->speed);}
#else
void evacuate_algo(Group*g){unsigned char out[2];if(check_base_pos(g)){if((g->meta->cell>>4)==g->x&&(g->meta->cell&15)==g->z){g->flags=0;g->mode=255;g->active=0;}else{g->angle=normalize(g->dir*45.0f*3.1415927410125732f/180.0f);move_base(g,out,0);}}else if(!get_move_target(g,g->target,0))move_base(g,&g->x,0);else move_to_target(g,g->speed);}
#endif
