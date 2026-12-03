#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef union {u128 q;u64 l[2];unsigned int w[4];} Quad;
extern char gVif1Packet[64];
extern Quad*sceVif1PkReserve(void*,int);
extern void draw_stage_by_link_object_main(void*,void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs: the pairs from quadword 3;
   no VIF code, no GIF tag) */
extern int dw2_native_gs(void*,int);
void draw_stage_by_link_object(void*object,int mode){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;if(!mode){Quad*p=d2_reserve(packet,24);p[3].l[0]=96;p[3].l[1]=21;p[4].l[0]=128;p[4].l[1]=59;dw2_native_gs(p,2);}draw_stage_by_link_object_main(packet,object,mode);}
#else
void draw_stage_by_link_object(void*object,int mode){void*packet=gVif1Packet+DW2_FRAME_PARITY*32;if(!mode){Quad*p=sceVif1PkReserve(packet,24);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000005;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c038000;p++;p->l[0]=0x1000000000008002ULL;p->l[1]=14;p++;p->l[0]=96;p->l[1]=21;p++;p->l[0]=128;p->l[1]=59;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}draw_stage_by_link_object_main(packet,object,mode);}
#endif
