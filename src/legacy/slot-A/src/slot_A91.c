#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;
typedef union {u64 l[2];unsigned int w[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs: the pairs from quadword 3;
   no VIF code, no GIF tag) */
extern int dw2_native_gs(void*,int);
void set_alphatest_on(void*packet,int mode){Quad*p=d2_reserve(packet,28);p[3].l[0]=0x8000000044ULL;p[3].l[1]=67;if(mode)p[4].l[0]=0x5000f;else p[4].l[0]=0x51001;p[4].l[1]=72;p[5].l[0]=0;p[5].l[1]=69;dw2_native_gs(p,3);}
#else
void set_alphatest_on(void*packet,int mode){Quad*p=sceVif1PkReserve(packet,28);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000006;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c048000;p++;p->l[0]=0x1000000000008003ULL;p->l[1]=14;p++;p->l[0]=0x8000000044ULL;p->l[1]=67;p++;if(mode)p->l[0]=0x5000f;else p->l[0]=0x51001;p->l[1]=72;p++;p->l[0]=0;p->l[1]=69;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}
#endif
