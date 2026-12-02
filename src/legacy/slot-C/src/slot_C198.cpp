typedef unsigned int u32;
extern "C" {extern u32 _2PU$g_disableAlphaEnv[8],_2PU$g_setupShadow[16];}
static inline void ref(u32*&p,u32*data,u32 size){p[0]=0x40000000|size;p[1]=(u32)data;p+=2;}
static inline void direct(u32*&p,u32 size){p[1]=0x50000000|size;p[0]=0;p+=2;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: the static packets (a GIF tag, then n drawing-state words) the list referenced, recorded into the opening's list
   (port/include/dw2_draw2d.h) */
static inline u32*pu_ref(u32*p,const u32*packet,unsigned int qwc,int n){d2_list_begin();d2_ref(packet,qwc);d2_tag(0,0);d2_ads((const d2_u64*)(packet+4),n);d2_tag_end();d2_list_end(p);return p;}
extern "C" u32*DisableAlphaBlend__2PUPUi(u32*p){return pu_ref(p,_2PU$g_disableAlphaEnv,2,1);}
extern "C" u32*SetupShadow__2PUPUi(u32*p){return pu_ref(p,_2PU$g_setupShadow,4,3);}
#else
extern "C" u32*DisableAlphaBlend__2PUPUi(u32*p){ref(p,_2PU$g_disableAlphaEnv,2);direct(p,2);return p;}
extern "C" u32*SetupShadow__2PUPUi(u32*p){ref(p,_2PU$g_setupShadow,4);direct(p,4);return p;}
#endif
