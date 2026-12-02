typedef unsigned long long u64;struct Display{unsigned int width;};extern struct Display*g_pDisplayInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: the frame buffer as the texture, recorded into the opening's list (port/include/dw2_draw2d.h): TEX0_1, TEX1_1 */
unsigned int*SetFrameBuffTexReg__9CEffect2DPUiUi(void*self,unsigned int*p,unsigned int buffer){unsigned int width=g_pDisplayInfo->width;u64 b,w;d2_u64 q[4];b=(u64)(buffer>>8)|0x200000000ULL;w=((u64)(width>>6)<<14)|0x28000000ULL;q[0]=b|w;q[1]=6;q[2]=96;q[3]=20;d2_list_ads(p,q,2);return p;}
#else
unsigned int*SetFrameBuffTexReg__9CEffect2DPUiUi(void*self,unsigned int*p,unsigned int buffer){unsigned int width=g_pDisplayInfo->width;u64 b,w;*p++=0x10000003;*p++=0;*p++=0x13000000;*p++=0x50000003;b=(u64)(buffer>>8)|0x200000000ULL;w=((u64)(width>>6)<<14)|0x28000000ULL;((u64*)p)[0]=0x1000000000008002ULL;((u64*)p)[1]=14;((u64*)p)[2]=b|w;((u64*)p)[3]=6;((u64*)p)[4]=96;((u64*)p)[5]=20;return p+12;}
#endif
