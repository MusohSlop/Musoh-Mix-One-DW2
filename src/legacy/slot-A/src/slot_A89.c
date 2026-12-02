#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;
typedef union {u64 l[2];unsigned int w[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs) */
extern int dw2_native_gs(void*,int);
Quad*set_alphatest_on2(void*packet){Quad*p=d2_reserve(packet,24);p[2].l[0]=0x1000000000008002ULL;p[2].l[1]=14;p[3].l[0]=0;p[3].l[1]=67;p[4].l[0]=0;p[4].l[1]=61;dw2_native_gs(p,2);return p+3;}
void set_draw_ministage_env(void*packet,int mode){Quad*p=d2_reserve(packet,20);p[2].l[0]=0x1000000000008001ULL;p[2].l[1]=14;if(mode)p[3].l[0]=0x5000f;else p[3].l[0]=0x5100f;p[3].l[1]=72;dw2_native_gs(p,1);}
#else
Quad*set_alphatest_on2(void*packet){Quad*p=sceVif1PkReserve(packet,24),*result;p->l[0]=0;p->l[1]=0;p->w[0]=0x10000005;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c038000;p++;p->l[0]=0x1000000000008002ULL;p->l[1]=14;p++;result=p;p->l[0]=0;p->l[1]=67;p++;p->l[0]=0;p->l[1]=61;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;return result;}
void set_draw_ministage_env(void*packet,int mode){Quad*p=sceVif1PkReserve(packet,20);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000004;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c028000;p++;p->l[0]=0x1000000000008001ULL;p->l[1]=14;p++;if(mode)p->l[0]=0x5000f;else p->l[0]=0x5100f;p->l[1]=72;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}
#endif
