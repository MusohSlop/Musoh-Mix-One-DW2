#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 q;struct {u64 nloop:15,eop:1,pad:30,pre:1,prim:11,flg:2,nreg:4;u64 reg0:4,regs:60;}b;} Tag;
extern void sceGifPkCnt(void*,int,int,int),sceGifPkOpenGifTag(void*,u128),sceGifPkReserve(void*,int),sceGifPkCloseGifTag(void*),sceGifPkTerminate(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void AddSetGsRegster(void*p,u64 reg,u64 value){d2_open_inline();d2_tag(0,0);d2_ad((int)reg,value);d2_tag_end();d2_close_gif(p);}   /* (the GIF channel's block as the renderer's draws) */
#else
void AddSetGsRegster(void*p,u64 reg,u64 value){Tag tag;u64*data;sceGifPkCnt(p,0,0,0);tag.q=(u128){0};tag.b.eop=1;tag.b.nreg=1;tag.b.reg0=14;sceGifPkOpenGifTag(p,tag.q);data=*(u64**)p;data[0]=value;data[1]=reg;sceGifPkReserve(p,4);sceGifPkCloseGifTag(p);sceGifPkTerminate(p);}
#endif
