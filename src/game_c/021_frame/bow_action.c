#include "region.h"
/* Europe (50 Hz): the bow turns at most 2.4 degrees a frame (US 2), the same step as 034_horse normal_action */
#if DW2_PAL
#define BOW_STEP 0.041887905448675156f
#else
#define BOW_STEP 0.03490658476948738f
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the archer's frame at its x86-64 offsets, as slot_A198 (the US copy of this unit) has it */
typedef struct{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[32]; void *dw2_p20[7]; char dw2_pad_3c[4];char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float rot[4];char pad2[112]; void *dw2_pc0[3]; char dw2_pad2_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad2_d0[220]; void *dw2_p1ac; char dw2_pad2_1b0[28]; void *dw2_p1cc;float target[4],bow[4];}Actor;
#else
typedef struct{char pad[64];float rot[4];char pad2[384];float target[4],bow[4];}Actor;
#endif
#define MAX(a,b) ((a)<(b)?(b):(a))
#define MIN(a,b) ((a)>(b)?(b):(a))
#define wrap(x) ((x)>3.1415927410125732f?(x)-6.2831854820251465f:(x)<=-3.1415927410125732f?(x)+6.2831854820251465f:(x))

void bow_action(Actor*a){float delta,limit;delta=wrap(a->target[0]-a->bow[0]);if(delta<0.0f){limit=wrap(a->rot[0]-0.5235987901687622f-a->bow[0]);delta=MAX(delta,MAX(limit,-BOW_STEP));}else{limit=wrap(a->rot[0]+0.5235987901687622f-a->bow[0]);delta=MIN(delta,MIN(limit,BOW_STEP));}a->bow[0]+=delta;delta=wrap(a->target[1]-a->bow[1]);if(delta<0.0f){limit=wrap(a->rot[1]-0.7853981852531433f-a->bow[1]);delta=MAX(delta,MAX(limit,-BOW_STEP));}else{limit=wrap(a->rot[1]+0.7853981852531433f-a->bow[1]);delta=MIN(delta,MIN(limit,BOW_STEP));}a->bow[1]+=delta;}
