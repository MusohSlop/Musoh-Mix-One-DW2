typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"     /* PC: the blocks recorded into the opening's list (d2_list_ads) */
#endif
#include "region.h"
/* ZBUF ZBP: SLES_500.57 moves the Z buffer to page 0xa0 (PAL 512-line frame buffers below it). */
#if DW2_REGION >= DW2_REGION_EU
#define ZBUF_ZBP 0xa0
#else
#define ZBUF_ZBP 0x8c
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the sprite packet's GIF tag is not written: RenderSprite records its words (legacy slot_F58) */
void *__Q27CSprite13SSpritePacket(void *self) {return self;}
#else
void *__Q27CSprite13SSpritePacket(void *self) {u64 *p=(u64 *)self;p[0]=0x308b400000008002ULL;p[1]=0x413;return self;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u32 *_SetLocusGSReg__FPUi(u32 *p) {d2_u64 q[4];q[0]=0x101000000ULL|ZBUF_ZBP;q[1]=0x4e;q[2]=0x8000000048ULL;q[3]=0x42;d2_list_ads(p,q,2);return p;}
#else
u32 *_SetLocusGSReg__FPUi(u32 *p) {u64 *q;*p++=0x10000003;*p++=0;*p++=0x11000000;*p++=0x50000003;q=(u64 *)p;q[0]=0x1000000000008002ULL;q[1]=14;q[2]=0x101000000ULL|ZBUF_ZBP;q[3]=0x4e;q[4]=0x8000000048ULL;q[5]=0x42;return p+12;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
u32 *SetFrameBuffGSReg__9CEffect2DPUi(void *self,u32 *p) {d2_u64 q[8];(void)self;q[0]=0x44;q[1]=0x42;q[2]=0x50042;q[3]=0x47;q[4]=0x60;q[5]=0x14;q[6]=0x10100008cULL;q[7]=0x4e;d2_list_ads(p,q,4);return p;}
#else
u32 *SetFrameBuffGSReg__9CEffect2DPUi(void *self,u32 *p) {u64 *q;(void)self;*p++=0x10000005;*p++=0;*p++=0x13000000;*p++=0x50000005;q=(u64 *)p;q[0]=0x1000000000008004ULL;q[1]=14;q[2]=0x44;q[3]=0x42;q[4]=0x50042;q[5]=0x47;q[6]=0x60;q[7]=0x14;q[8]=0x10100008cULL;q[9]=0x4e;return p+20;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
/* (CLocus: the basis matrix at 0x1170, the entries from 0x90) */
void MakeBasisMatrix__6CLocus(void *self) {float *p=(float *)((u8 *)self+0x1170);p[0]=-.5f;p[1]=1.5f;p[2]=-1.5f;p[3]=.5f;p[4]=1.f;p[5]=-2.5f;p[6]=2.f;p[7]=-.5f;p[8]=-.5f;p[9]=0.f;p[10]=.5f;p[11]=0.f;p[12]=0.f;p[13]=1.f;p[14]=0.f;p[15]=0.f;}
void SetLocusColor__6CLocusiPUcT2(void *self,s32 i,const u8 *a,const u8 *b) {if(i<6){u8 *p=(u8 *)self+(i*720+144);p[0x2bc]=a[0];p[0x2bd]=a[1];p[0x2be]=a[2];p[0x2bf]=a[3];p[0x2c0]=b[0];p[0x2c1]=b[1];p[0x2c2]=b[2];p[0x2c3]=a[3];}}
#else
void MakeBasisMatrix__6CLocus(void *self) {float *p=(float *)((u8 *)self+0x1160);p[0]=-.5f;p[1]=1.5f;p[2]=-1.5f;p[3]=.5f;p[4]=1.f;p[5]=-2.5f;p[6]=2.f;p[7]=-.5f;p[8]=-.5f;p[9]=0.f;p[10]=.5f;p[11]=0.f;p[12]=0.f;p[13]=1.f;p[14]=0.f;p[15]=0.f;}
void SetLocusColor__6CLocusiPUcT2(void *self,s32 i,const u8 *a,const u8 *b) {if(i<6){u8 *p=(u8 *)self+(i*720+128);p[0x2bc]=a[0];p[0x2bd]=a[1];p[0x2be]=a[2];p[0x2bf]=a[3];p[0x2c0]=b[0];p[0x2c1]=b[1];p[0x2c2]=b[2];p[0x2c3]=a[3];}}
#endif
