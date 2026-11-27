#include "region.h"
/* SLES_500.57 runs at 50 Hz: frame counts 5/6, per-frame steps 6/5 */
#if DW2_REGION >= DW2_REGION_EU
#define HZ(ntsc, pal) (pal)
#else
#define HZ(ntsc, pal) (ntsc)
#endif
extern int SetMobjRot(void*,int,unsigned short,float),SetMobjPos(void*,int,unsigned short,float);
int SetRevolvingDoorCW(void *obj){return SetMobjRot(obj,1,HZ(180,150),HZ(0.008726646192371845f,0.010471975430846214f));}
int SetRevolvingDoorCC(void *obj){return SetMobjRot(obj,1,HZ(180,150),HZ(-0.008726646192371845f,-0.010471975430846214f));}
int SetSlidingDoorH(void *obj){return SetMobjPos(obj,0,60,4.0f);}
