typedef unsigned int u32;
extern u32 _2PU$g_enableAlphaEnv[20];
extern u32 _2PU$g_disableZBuffer[20];
extern u32 _2PU$g_defaultDTHE[16];
extern u32 _2PU$g_disableAlphaEnv[8];
extern u32 _2PU$g_setupShadow[16];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
/* PC: the static packets (_GLOBAL_$I$_2PU$g_enableAlphaEnv: VIF codes, a GIF tag, then n drawing-state words) the list
   referenced: their words recorded into the opening's list (port/include/dw2_draw2d.h) */
static u32 *pu_ref(u32 *p,const u32 *packet,unsigned int qwc,int n) {d2_list_begin();d2_ref(packet,qwc);d2_tag(0,0);d2_ads((const d2_u64 *)(packet+8),n);d2_tag_end();d2_list_end(p);return p;}
u32 *EnableAlphaBlend__2PUPUi(u32 *p) {return pu_ref(p,_2PU$g_enableAlphaEnv,5,3);}
u32 *DisableZBuffer__2PUPUi(u32 *p) {return pu_ref(p,_2PU$g_disableZBuffer,5,3);}
u32 *SetupDefaultDTHE__2PUPUi(u32 *p) {return pu_ref(p,_2PU$g_defaultDTHE,4,2);}
#else
u32 *EnableAlphaBlend__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_enableAlphaEnv;p[0]=0x40000005;p[2]=0;p[3]=0;return p+4;}
u32 *DisableZBuffer__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_disableZBuffer;p[0]=0x40000005;p[2]=0;p[3]=0;return p+4;}
u32 *SetupDefaultDTHE__2PUPUi(u32 *p) {p[1]=(u32)_2PU$g_defaultDTHE;p[0]=0x40000004;p[2]=0;p[3]=0;return p+4;}
#endif
