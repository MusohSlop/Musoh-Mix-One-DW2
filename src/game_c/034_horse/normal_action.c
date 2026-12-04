#include "ee_macros.h"
#include "region.h"
/* Hand-made copy of the SDK record slot-A/vector_math/horse_normal_explicit_defaults.c, so the European build can take a region guard. */
typedef struct {unsigned pad,frames;} Motion;
typedef struct {
 float frame;char p0[4];float offset;char p1[12];float turnSpeed,target;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC (64-bit): 034_horse.h's HorseInfo: its pointers 8 bytes, 16-aligned at 0x40 and 0xd0 */
 void *dw2_p20;unsigned *status;void *dw2_p28[2];Motion *motion;
 void *dw2_p34[2];short action;char p5[2];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_p5_40[4];float heading;char p6[8];float position[4];
 char p7[0xc0-0x60];void *dw2_pc0[3];char dw2_p7_cc[4];char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_p7_d0[0x150-0xd0];float previous[4];char p8[52];unsigned flags;
#else
 char p2[4];unsigned *status;char p3[8];Motion *motion;
 char p4[8];short action;char p5[6];float heading;char p6[8];float position[4];
 char p7[240];float previous[4];char p8[52];unsigned flags;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 char p9[__SIZEOF_POINTER__ == 8 ? 44 : 36];float desired;   /* (the ground pointer at 0x1ac) */
#else
 char p9[36];float desired;
#endif
} Horse;
#if DW2_PAL
/* Europe: 1.2 times the 60 Hz turn step a frame; fptosi is a pure conversion, so h->action is kept across it */
#define NA_TURN 0.041887905448675156f
extern int fptosi(float) __attribute__((const));
#else
#define NA_TURN 0.03490658476948738f
#endif
extern int rand(void);
#if DW2_REGION >= DW2_REGION_EU
/* Europe: the float argument is set up first at this call site (as in 048_event); the EE uses separate argument banks. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_next_motion(int,Horse*,float);
#define set_next_motion(f,n,h) (set_next_motion)(n,h,f)   /* PC: the definition takes the float last */
#else
extern void set_next_motion(float,int,Horse*);
#endif
#else
extern void set_next_motion(int,Horse*,float);
#endif
int normal_action(Horse *h){
 int next=511,active=h->desired!=6.2831854820251465f;
 float delta=h->desired-h->heading,heading=h->heading,frame;
 if(delta>3.1415927410125732f)delta-=6.2831854820251465f;
 else if(delta<=-3.1415927410125732f)delta+=6.2831854820251465f;
 frame=h->frame;
 {float current=frame;
 if(next==511){
 switch(h->action){
 case 0:case 1:case 2:
  if(active){
   if(h->flags&0x4000){
    if(ee_fabs_mask(delta)<=0.7853981852531433f)next=10;
    else if(ee_fabs_mask(delta)>=2.356194496154785f)next=11;
    else if(delta>0.7853981852531433f)next=13;else next=12;
   }else{
    if(ee_fabs_mask(delta)<=0.7853981852531433f)next=3;
    else if(ee_fabs_mask(delta)>=2.356194496154785f)next=4;
    else if(delta>0.7853981852531433f)next=6;else next=5;
    h->target=h->desired;h->turnSpeed=3.0f;
   }
#if DW2_PAL
  }else if(fptosi(current)>=fptosi((float)h->motion->frames-h->offset)){ /* Europe: 50 Hz steps can pass the last frame */
#else
  }else if(current==(float)h->motion->frames-h->offset){
#endif
   if(h->action<3){if(h->action>0)next=0;else next=(rand()%4)%3;}else next=(rand()%4)%3;
  }
  break;
 case 10:case 11:case 12:case 13:
  if(h->flags&0x4000){
  if(active){
   if(ee_fabs_mask(delta)<=0.7853981852531433f)next=10;
   else if(ee_fabs_mask(delta)>=2.356194496154785f)next=11;
   else if(delta>0.7853981852531433f)next=13;else next=12;
   if(next==h->action)next=511;
  }else next=0;}else next=0;
  break;
 case 3:case 4:case 5:case 6:case 7:
  if(h->flags&0x4000)next=8;
  else if(active){
   float turn;
   if(delta>NA_TURN)turn=NA_TURN;
   else if(delta< -NA_TURN)turn=-NA_TURN;else turn=delta;
   h->heading=heading+turn;
   if(!(*h->status&0x00800000)){
    float position[4],s,c;float dx=h->position[0]-h->previous[0],dz=h->position[2]-h->previous[2];float x=h->previous[0],z=h->previous[2];
    position[0]=dx;position[1]=0;position[2]=dz;
    ee_vu0_sincos(turn,&s,&c);
    x=x+dx*c+dz*s;z=z-dx*s+dz*c;
    h->position[0]=x;h->position[2]=z;
   }
  }else next=h->action==7?8:0;
  break;
 }
 }}
#if DW2_REGION >= DW2_REGION_EU
 if(next!=511){set_next_motion(frame,next,h);return 1;}
#else
 if(next!=511){set_next_motion(next,h,frame);return 1;}
#endif
 return 0;
}
