#include "region.h"
/* EU (SLES_500.57): PAL display x origin. */
#if DW2_REGION >= DW2_REGION_EU
#define PCRTC_INIT_DX 240
#elif DW2_REGION >= DW2_REGION_US
#define PCRTC_INIT_DX 210
#else
#define PCRTC_INIT_DX 210
#endif
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { int mode;u8 rest[36]; } Display40;
typedef struct{u32 low,high;u64 display;}Display16;
extern u8 *_pgsDBuff;
extern int _bPCRTCBlur;
extern unsigned int _uiFrameNum;
extern Display16 sSysDisp1[2];
static inline void SetField(u32*p,u32 mask,u32 value){*p=(*p&~mask)|value;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a plain C name (the opening declares it so, include/135_OpeningManager.h): no symbol named for the GS's types */
void g_InitPCRTC(void *buffer) {
#else
void g_InitPCRTC__FP10sceGsDBuff(void *buffer) {
#endif
    Display40 *p=(Display40 *)buffer;
    Display16 *out=sSysDisp1;
    int i;
    _pgsDBuff=(u8 *)buffer;
    for(i=0;i<2;i++,p++,out++) {
        p->mode&=~1;
        ((u8 *)p)[1]=190;
        SetField(&out->low,511u,PCRTC_INIT_DX);
        SetField(&out->low,63u<<9,10u<<9);
        SetField(&out->low,31u<<15,0);
        SetField(&out->high,2047u,0);
        SetField(&out->high,2047u<<11,0);
        out->display=*(u64 *)((u8 *)p+24);
    }
    _uiFrameNum=0;
    _bPCRTCBlur=0;
}
