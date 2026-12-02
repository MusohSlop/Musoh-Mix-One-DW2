typedef unsigned int u32;typedef unsigned long long u64;
static inline void dma(u32*&p){p[0]=0x10000002;p[1]=0;p+=2;}
static inline void fog(u32*&p,u64 color){p[0]=0;p[1]=0x50000002;u64*q=(u64*)(p+2);*q++=0x1000000000008001ULL;*q++=14;*q++=color;*q++=61;p=(u32*)q;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: the fog colour recorded into the opening's list (port/include/dw2_draw2d.h) */
extern "C" u32*SetupFogColor__2PUPUiUcUcUc(u32*p,unsigned char r,unsigned char g,unsigned char b){u64 color=(u64)r|((u64)g<<8)|((u64)b<<16);d2_u64 q[2];q[0]=color;q[1]=61;d2_list_ads(p,q,1);return p;}
#else
extern "C" u32*SetupFogColor__2PUPUiUcUcUc(u32*p,unsigned char r,unsigned char g,unsigned char b){u64 color=(u64)r|((u64)g<<8)|((u64)b<<16);dma(p);fog(p,color);return p;}
#endif
