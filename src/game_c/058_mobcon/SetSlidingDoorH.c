#include "region.h"
/* SLES_500.57 runs at 50 Hz: frame counts 5/6, per-frame steps 6/5 */
#if DW2_REGION >= DW2_REGION_EU
#define HZ(ntsc, pal) (pal)
#else
#define HZ(ntsc, pal) (ntsc)
#endif
extern int SetMobjRot(void*,int,unsigned short,float),SetMobjPos(void*,int,unsigned short,float);
int SetRevolvingDoorCW(void *obj){return SetMobjRot(obj,1,180,0.008726646192371845f);}
int SetRevolvingDoorCC(void *obj){return SetMobjRot(obj,1,180,-0.008726646192371845f);}
int SetSlidingDoorH(void *obj){return SetMobjPos(obj,0,HZ(60,50),4.0f);}
