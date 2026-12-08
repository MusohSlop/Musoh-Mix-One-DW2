#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#endif
typedef unsigned char u8;
struct Def{char pad[18];u8 character;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Unit{float x,z,unused[2],targetx,targetz,angle;u8 direction,pad0,from[2],pad1[2],dest[2],pad2[2],count,bit;unsigned short timer,hp,current,max;u8 team,move,wait,killer,pad3,mode,pad4[21],flag;DW2_REL32(struct Def) definition;};
#else
struct Unit{float x,z,unused[2],targetx,targetz,angle;u8 direction,pad0,from[2],pad1[2],dest[2],pad2[2],count,bit;unsigned short timer,hp,current,max;u8 team,move,wait,killer,pad3,mode,pad4[21],flag;struct Def*definition;};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Actor{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad0[8];u8 grid[2];char pad1[2];unsigned short hp;char pad2[8];u8 type;char pad3[2];u8 target;char pad4[2];u8 dead;char pad5[83]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84;void*horse;char pad6[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad6_90[4];float angle;char pad7[120]; void *dw2_p110[3]; char dw2_pad7_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad7_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float x,y,z;char pad8[80]; void *dw2_p1fc; char dw2_pad8_200[28]; void *dw2_p21c; char dw2_pad8_220[48];};
#else
struct Actor{char pad0[8];u8 grid[2];char pad1[2];unsigned short hp;char pad2[8];u8 type;char pad3[2];u8 target;char pad4[2];u8 dead;char pad5[107];void*horse;char pad6[8];float angle;char pad7[264];float x,y,z;char pad8[164];};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Battle{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));struct Actor actors[9];u8 unused,selected;unsigned short killer,status;char tail[6]; void *dw2_p14dc;};
#else
struct Battle{struct Actor actors[9];u8 unused,selected;unsigned short killer,status;char tail[10];};
#endif
extern struct Battle*unit_group;
extern void dead_check(struct Unit*,int),set_from_unit_block_check(struct Unit*),KillHorse(void*);
void set_from_unit_group(struct Unit*p,struct Battle*b){
 struct Actor*a=&b->actors[b->selected];float angle;int i;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(DW2_REL(p->definition)->character==4){angle=p->direction*45.0f*3.1415927410125732f/180.0f;p->x=p->targetx;p->z=p->targetz;p->from[0]=p->dest[0];p->from[1]=p->dest[1];
#else
 if(p->definition->character==4){angle=p->direction*45.0f*3.1415927410125732f/180.0f;p->x=p->targetx;p->z=p->targetz;p->from[0]=p->dest[0];p->from[1]=p->dest[1];
#endif
  if(angle>3.1415927410125732f)angle-=6.2831854820251465f;else if(angle<=-3.1415927410125732f)angle+=6.2831854820251465f;p->angle=angle;}
 else{p->x=a->x;p->z=a->z;p->from[0]=a->grid[0];p->from[1]=a->grid[1];angle=a->angle;
  if(angle>3.1415927410125732f)angle-=6.2831854820251465f;else if(angle<=-3.1415927410125732f)angle+=6.2831854820251465f;p->angle=angle;}p->hp=a->hp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(b->selected){p->count=0;p->current=0;p->hp=0;p->killer=unit_group[DW2_SLOT(b->actors[0].target)].killer;}
#else
 if(b->selected){p->count=0;p->current=0;p->hp=0;p->killer=unit_group[b->actors[0].target].killer;}
#endif
 dead_check(p,b->selected);b->killer=255;b->status=1;p->mode=145;p->flag=((u8*)b)[34];set_from_unit_block_check(p);
 for(i=0,a=b->actors;i<9;i++,a++){if(!a->dead&&a->type==4)KillHorse(a->horse);}
}
