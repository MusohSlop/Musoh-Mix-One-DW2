#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_native.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned int u128 __attribute__((mode(TI)));typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];float f[4];} Quad;
extern int Fog_color[4];extern float Fog_inf[6],GsWSMATRIX[16],SCRNCLIP2[16];extern Quad*sceVif1PkReserve(void*,int);extern void sceVu0CopyMatrix(void*,void*);
extern int Boxpot_cnt;extern char gVif1Packet[64];extern void disp_boxpot_shadow(void*),stage_clip_and_draw_transparent(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the draw environment and the register writes handed to the natives (port/src/native_stage.c; the register
   writes' pairs from quadword 3: no VIF code, no GIF tag) */
extern int dw2_native_drawenv(void*),dw2_native_gs(void*,int);
void draw_stage_transparent(void){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;if(Boxpot_cnt){disp_boxpot_shadow(packet);Boxpot_cnt=0;}{Quad*q=d2_reserve(packet,52);q[2].q=(u128){0};q[2].f[2]=Fog_inf[4];q[2].f[3]=Fog_inf[5];q[3].q=(u128){0};q[3].l[0]=DW2_RUN_LO(0,DW2_RUN_VERTICES_PRIM);q[3].l[1]=DW2_RUN_HI(0x27d,0);sceVu0CopyMatrix(q+4,GsWSMATRIX);sceVu0CopyMatrix(q+8,SCRNCLIP2);dw2_native_drawenv(q);}
{Quad*p=d2_reserve(packet,24);p[3].l[0]=96;p[3].l[1]=21;p[4].l[0]=128;p[4].l[1]=59;dw2_native_gs(p,2);}{Quad*p=d2_reserve(packet,28);p[3].l[0]=0x8000000044ULL;p[3].l[1]=67;p[4].l[0]=0x5000f;p[4].l[1]=72;p[5].l[0]=0;p[5].l[1]=69;dw2_native_gs(p,3);}stage_clip_and_draw_transparent();}
#else
void draw_stage_transparent(void){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;if(Boxpot_cnt){disp_boxpot_shadow(packet);Boxpot_cnt=0;}{Quad*q=sceVif1PkReserve(packet,52);q[0].q=(u128){0};q[0].w[0]=0x1000000c;q[1].q=(u128){0};q[1].w[0]=0x11000000;q[1].w[3]=0x6c0a0062;q[2].q=(u128){0};q[2].f[2]=Fog_inf[4];q[2].f[3]=Fog_inf[5];q[3].q=(u128){0};q[3].l[0]=0x313ec00000008000ULL;q[3].l[1]=1042;sceVu0CopyMatrix(q+4,GsWSMATRIX);sceVu0CopyMatrix(q+8,SCRNCLIP2);q[12].q=(u128){0};q[12].w[2]=0x0300006c;q[12].w[3]=0x020001ca;q[12].w[0]=0x14000400;}
{Quad*p=sceVif1PkReserve(packet,24);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000005;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c038000;p++;p->l[0]=0x1000000000008002ULL;p->l[1]=14;p++;p->l[0]=96;p->l[1]=21;p++;p->l[0]=128;p->l[1]=59;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}{Quad*p=sceVif1PkReserve(packet,28);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000006;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c048000;p++;p->l[0]=0x1000000000008003ULL;p->l[1]=14;p++;p->l[0]=0x8000000044ULL;p->l[1]=67;p++;p->l[0]=0x5000f;p->l[1]=72;p++;p->l[0]=0;p->l[1]=69;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}stage_clip_and_draw_transparent();}
#endif
