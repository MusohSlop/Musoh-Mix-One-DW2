#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_native.h"
#endif
typedef unsigned int u128 __attribute__((mode(TI)));typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];float f[4];} Quad;
extern int Fog_color[4];extern float Fog_inf[6],GsWSMATRIX[16],SCRNCLIP2[16];extern Quad*sceVif1PkReserve(void*,int);extern void sceVu0CopyMatrix(void*,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the drawing state and the draw environment handed to the natives (port/src/native_stage.c, dw2_native_direct:
   the pairs from quadword 3, no VIF code and no GIF tag; dw2_native_drawenv: quadwords 2-11) */
extern int dw2_native_direct(void*,int),dw2_native_drawenv(void*);
void set_stage_draw_env(void*packet,int mode){Quad*p=d2_reserve(packet,32),*d=p;p+=3;p->l[0]=(u64)Fog_color[0]|((u64)Fog_color[1]<<8)|((u64)Fog_color[2]<<16);p->l[1]=61;p++;p->l[0]=0x5000f;p->l[1]=72;p++;p->l[0]=128;p->l[1]=59;p++;if(mode)p->l[0]=0xff5c00000364ULL;else p->l[0]=96;p->l[1]=21;p++;p->l[0]=0x4000000044ULL;p->l[1]=67;dw2_native_direct(d,5);{Quad*q=d2_reserve(packet,52);q[2].q=(u128){0};q[2].f[2]=Fog_inf[4];q[2].f[3]=Fog_inf[5];q[3].q=(u128){0};q[3].l[0]=DW2_RUN_LO(0,DW2_RUN_VERTICES_PRIM);q[3].l[1]=DW2_RUN_HI(0x27d,0);sceVu0CopyMatrix(q+4,GsWSMATRIX);sceVu0CopyMatrix(q+8,SCRNCLIP2);dw2_native_drawenv(q);}
#else
void set_stage_draw_env(void*packet,int mode){Quad*p=sceVif1PkReserve(packet,32);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000007;p++;p->q=(u128){0};p->w[3]=0x50000006;p->w[0]=0x11000000;p++;p->l[0]=0x1000000000008005ULL;p->l[1]=14;p++;p->l[0]=(u64)Fog_color[0]|((u64)Fog_color[1]<<8)|((u64)Fog_color[2]<<16);p->l[1]=61;p++;p->l[0]=0x5000f;p->l[1]=72;p++;p->l[0]=128;p->l[1]=59;p++;if(mode)p->l[0]=0xff5c00000364ULL;else p->l[0]=96;p->l[1]=21;p++;p->l[0]=0x4000000044ULL;p->l[1]=67;{Quad*q=sceVif1PkReserve(packet,52);q[0].q=(u128){0};q[0].w[0]=0x1000000c;q[1].q=(u128){0};q[1].w[0]=0x11000000;q[1].w[3]=0x6c0a0062;q[2].q=(u128){0};q[2].f[2]=Fog_inf[4];q[2].f[3]=Fog_inf[5];q[3].q=(u128){0};q[3].l[0]=0x313ec00000008000ULL;q[3].l[1]=1042;sceVu0CopyMatrix(q+4,GsWSMATRIX);sceVu0CopyMatrix(q+8,SCRNCLIP2);q[12].q=(u128){0};q[12].w[2]=0x0300006c;q[12].w[3]=0x020001ca;q[12].w[0]=0x14000400;}
#endif
}