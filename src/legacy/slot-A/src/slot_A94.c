#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
extern int Fog_color[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void set_fogc_test(void*packet,int mode){Quad*p=d2_reserve(packet,32);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000007;p++;p->q=(u128){0};p->w[3]=0x50000006;p->w[0]=0x11000000;p++;p->l[0]=0x1000000000008005ULL;p->l[1]=14;p++;p->l[0]=(u64)Fog_color[0]|((u64)Fog_color[1]<<8)|((u64)Fog_color[2]<<16);p->l[1]=61;p++;p->l[0]=0x5000f;p->l[1]=72;p++;p->l[0]=128;p->l[1]=59;p++;if(mode)p->l[0]=0xff5c00000364ULL;else p->l[0]=96;p->l[1]=21;p++;p->l[0]=0x4000000044ULL;p->l[1]=67;}
#else
void set_fogc_test(void*packet,int mode){Quad*p=sceVif1PkReserve(packet,32);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000007;p++;p->q=(u128){0};p->w[3]=0x50000006;p->w[0]=0x11000000;p++;p->l[0]=0x1000000000008005ULL;p->l[1]=14;p++;p->l[0]=(u64)Fog_color[0]|((u64)Fog_color[1]<<8)|((u64)Fog_color[2]<<16);p->l[1]=61;p++;p->l[0]=0x5000f;p->l[1]=72;p++;p->l[0]=128;p->l[1]=59;p++;if(mode)p->l[0]=0xff5c00000364ULL;else p->l[0]=96;p->l[1]=21;p++;p->l[0]=0x4000000044ULL;p->l[1]=67;}
#endif
