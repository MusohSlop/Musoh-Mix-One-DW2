#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_native.h"
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];float f[4];} Quad;
extern Quad*sceVif1PkReserve(void*,int);
extern void sceVu0CopyMatrix(void*,void*);
extern float Fog_inf[6],SCRNCLIP2[16];
extern char GsWSMATRIX[64];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the draw environment handed to the natives (port/src/native_stage.c, dw2_native_drawenv) */
extern int dw2_native_drawenv(void*);
void set_world_env(void*packet){Quad*p=d2_reserve(packet,52);p[2].q=(u128){0};p[2].f[2]=Fog_inf[4];p[2].f[3]=Fog_inf[5];p[3].q=(u128){0};p[3].l[0]=DW2_RUN_LO(0,DW2_RUN_VERTICES_PRIM);p[3].l[1]=DW2_RUN_HI(0x27d,0);sceVu0CopyMatrix(p+4,GsWSMATRIX);sceVu0CopyMatrix(p+8,SCRNCLIP2);dw2_native_drawenv(p);}
#else
void set_world_env(void*packet){Quad*p=sceVif1PkReserve(packet,52);p[1].q=(u128){0};p[0].q=(u128){0};p[0].w[0]=0x1000000c;p[1].w[0]=0x11000000;p[1].w[3]=0x6c0a0062;p[2].q=(u128){0};p[2].f[2]=Fog_inf[4];p[2].f[3]=Fog_inf[5];p[3].q=(u128){0};p[3].l[0]=0x313ec00000008000ULL;p[3].l[1]=0x412;sceVu0CopyMatrix(p+4,GsWSMATRIX);sceVu0CopyMatrix(p+8,SCRNCLIP2);p[12].q=(u128){0};p[12].w[2]=0x0300006c;p[12].w[3]=0x020001ca;p[12].w[0]=0x14000400;}
#endif
