#include "region.h"
/* SLES_500.57 runs at 50 Hz: frame counts 5/6, per-frame steps 6/5 */
#if DW2_REGION >= DW2_REGION_EU
#define HZ(ntsc, pal) (pal)
#else
#define HZ(ntsc, pal) (ntsc)
#endif
struct Object58 {unsigned char pad0[12];struct Object58 *child;unsigned char pad1[32];int state;};
struct Mobj58 {unsigned char pad0[0x48];struct Object58 *object;unsigned char pad1[8];unsigned char index;unsigned char tail[11];};
extern unsigned long long eventTable;
extern int SetMobjRot(struct Mobj58*,int,int,float);
extern void ResetGobjAndCobj(struct Object58*,struct Object58*,int);
int SetBridge(struct Mobj58 *p){struct Object58 *obj,*child;if(SetMobjRot(p,0,HZ(180,150),HZ(-0.007757017854601145f,-0.009308422915637493f)))return 1;obj=p->object;child=obj->child;child->state=0;obj->state=0;ResetGobjAndCobj(child,obj,1);eventTable|=1<<((p->index+10)&31);return 0;}
