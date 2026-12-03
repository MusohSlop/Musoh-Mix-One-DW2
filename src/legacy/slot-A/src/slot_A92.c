#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {u128 q;u64 l[2];} Quad;
extern void sceVif1PkCnt(void*,int),sceVif1PkAlign(void*,int,int),sceVif1PkOpenDirectCode(void*,int),sceVif1PkAddDirectDataN(void*,void*,int),sceVif1PkCloseDirectCode(void*),sceVif1PkTerminate(void*);
extern void *gDrawDmaChan;
extern char gSetDIMX[2][64];
extern u64 gDither[2];
extern void sceDmaSend(void*,void*),sceGsSyncPath(int,int),FlushCache(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the same GIF data, sent as the draw environment is (port/src/gslib.c): no DMA chain */
extern int sceGsPutDrawEnv(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void set_dimx(int i){r_draw_state(gSetDIMX[i]+32,1,0,0);r_sync(0);}   /* (PC: the dither pair after the data's tag, one word) */
#else
void set_dimx(int i){sceGsPutDrawEnv(gSetDIMX[i]+16);sceGsSyncPath(0,0);}
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void set_dimx(int i){sceDmaSend(gDrawDmaChan,gSetDIMX[i]);r_sync(0);}
#else
void set_dimx(int i){sceDmaSend(gDrawDmaChan,gSetDIMX[i]);sceGsSyncPath(0,0);}
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void AddSetGsRegsterVif1(void*p,u64 reg,u64 value){d2_open_inline();d2_tag(0,0);d2_ad((int)reg,value);d2_tag_end();d2_close(p);}
void set_dimx2(void*p,int i){d2_open_inline();d2_tag(0,0);d2_ad(69,1);d2_ad(68,gDither[i]);d2_tag_end();d2_close(p);}
#else
void AddSetGsRegsterVif1(void*p,u64 reg,u64 value){Quad tag;sceVif1PkCnt(p,0);sceVif1PkAlign(p,2,3);sceVif1PkOpenDirectCode(p,0);tag.l[0]=0x1000000000008001ULL;tag.l[1]=14;sceVif1PkAddDirectDataN(p,&tag,1);tag.l[0]=value;tag.l[1]=reg;sceVif1PkAddDirectDataN(p,&tag,1);sceVif1PkCloseDirectCode(p);sceVif1PkTerminate(p);}
void set_dimx2(void*p,int i){Quad tag;sceVif1PkCnt(p,0);sceVif1PkAlign(p,2,0);sceVif1PkAlign(p,2,3);sceVif1PkOpenDirectCode(p,0);tag.l[0]=0x1000000000008002ULL;tag.l[1]=14;sceVif1PkAddDirectDataN(p,&tag,1);tag.l[0]=1;tag.l[1]=69;sceVif1PkAddDirectDataN(p,&tag,1);tag.l[0]=gDither[i];tag.l[1]=68;sceVif1PkAddDirectDataN(p,&tag,1);sceVif1PkCloseDirectCode(p);sceVif1PkTerminate(p);}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* (PC: the pair, one word, and the primitive it starts (PRIM 0), by name (port/src/render.c, r_draw_state); no DMA tag,
   no GIF tag) */
void SetGsRegster(u64 reg,u64 value){Quad pair;pair.l[0]=value;pair.l[1]=reg;r_draw_state(&pair,1,1,0);r_sync(0);}
#else
void SetGsRegster(u64 reg,u64 value){Quad tags[4];tags[0].l[0]=0x70000002;tags[0].l[1]=0;tags[1].l[0]=0x1000400000008001ULL;tags[1].l[1]=14;tags[2].l[0]=value;tags[2].l[1]=reg;sceGsPutDrawEnv(&tags[1]);sceGsSyncPath(0,0);}
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void SetGsRegster(u64 reg,u64 value){Quad tags[4];tags[0].l[0]=0x70000002;tags[0].l[1]=0;tags[1].l[0]=0x1000400000008001ULL;tags[1].l[1]=14;tags[2].l[0]=value;tags[2].l[1]=reg;sceDmaSend(gDrawDmaChan,tags);r_sync(0);}
#else
void SetGsRegster(u64 reg,u64 value){Quad tags[4];tags[0].l[0]=0x70000002;tags[0].l[1]=0;tags[1].l[0]=0x1000400000008001ULL;tags[1].l[1]=14;tags[2].l[0]=value;tags[2].l[1]=reg;FlushCache(0);sceDmaSend(gDrawDmaChan,tags);sceGsSyncPath(0,0);}
#endif
#endif
