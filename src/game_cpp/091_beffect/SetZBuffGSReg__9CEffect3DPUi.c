typedef unsigned int u32;
typedef unsigned long long u64;
#include "region.h"
/* ZBUF ZBP: SLES_500.57 moves the Z buffer to page 0xa0 (PAL 512-line frame buffers below it). */
#if DW2_REGION >= DW2_REGION_EU
#define ZBUF_ZBP 0xa0
#else
#define ZBUF_ZBP 0x8c
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: each block of drawing-state words is recorded into the opening's list where it would have been written
   (port/include/dw2_draw2d.h, d2_list_ads); nothing is written into the list */
#define PACKET(name,data,reg) u32 *name(void *self,u32 *p) { d2_u64 q[2];(void)self;q[0]=(data);q[1]=(reg);d2_list_ads(p,q,1);return p; }
#else
#define PACKET(name,data,reg) u32 *name(void *self,u32 *p) { u64 *q;(void)self;*p++=0x10000002;*p++=0;*p++=0x13000000;*p++=0x50000002;q=(u64 *)p;q[0]=0x1000000000008001ULL;q[1]=14;q[2]=(data);q[3]=(reg);return p+8; }
#endif
PACKET(SetZTestGSReg__9CEffect3DPUi,0x6004bULL,0x47)
PACKET(SetZTestGSReg__9CEffect2DPUi,0x6004bULL,0x47)
PACKET(ResetZTestGSReg__9CEffect3DPUi,0x7004bULL,0x47)
PACKET(ResetZTestGSReg__9CEffect2DPUi,0x7004bULL,0x47)
PACKET(ResetZBuffGSReg__9CEffect3DPUi,0x1000000ULL|ZBUF_ZBP,0x4e)
PACKET(SetZBuffGSReg__9CEffect3DPUi,0x101000000ULL|ZBUF_ZBP,0x4e)
PACKET(SetAlphaGSReg__9CEffect3DPUi,0x8000000048ULL,0x42)
PACKET(SetAlphaGSReg__9CEffect2DPUi,0x8000000048ULL,0x42)
PACKET(ResetAlphaGSReg__9CEffect3DPUi,0x8000000044ULL,0x42)
PACKET(ResetAlphaGSReg__9CEffect2DPUi,0x8000000044ULL,0x42)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u32 *ResetFrameBuffGSReg__9CEffect2DPUi(void *self,u32 *p) { d2_u64 q[4];(void)self;q[0]=0x5004b;q[1]=0x47;q[2]=0x100008c;q[3]=0x4e;d2_list_ads(p,q,2);return p; }
#else
u32 *ResetFrameBuffGSReg__9CEffect2DPUi(void *self,u32 *p) { u64 *q;(void)self;*p++=0x10000003;*p++=0;*p++=0x13000000;*p++=0x50000003;q=(u64 *)p;q[0]=0x1000000000008002ULL;q[1]=14;q[2]=0x5004b;q[3]=0x47;q[4]=0x100008c;q[5]=0x4e;return p+12; }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u32 *_ResetLocusGSReg__FPUi(u32 *p) { d2_u64 q[4];q[0]=0x1000000|ZBUF_ZBP;q[1]=0x4e;q[2]=0x44;q[3]=0x42;d2_list_ads(p,q,2);return p; }
#else
u32 *_ResetLocusGSReg__FPUi(u32 *p) { u64 *q;*p++=0x10000003;*p++=0;*p++=0x11000000;*p++=0x50000003;q=(u64 *)p;q[0]=0x1000000000008002ULL;q[1]=14;q[2]=0x1000000|ZBUF_ZBP;q[3]=0x4e;q[4]=0x44;q[5]=0x42;return p+12; }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u32 *ChangeFrameBuff__9CEffect2DPUiUi(void *self,u32 *p,u32 frame) {d2_u64 q[2];(void)self;q[0]=(frame>>13)|0xa0000;q[1]=0x4c;d2_list_ads(p,q,1);return p;}
#else
u32 *ChangeFrameBuff__9CEffect2DPUiUi(void *self,u32 *p,u32 frame) {u64 *q;(void)self;*p++=0x10000002;*p++=0;*p++=0x13000000;*p++=0x50000002;q=(u64 *)p;q[0]=0x1000000000008001ULL;q[1]=14;q[2]=(frame>>13)|0xa0000;q[3]=0x4c;return p+8;}
#endif
