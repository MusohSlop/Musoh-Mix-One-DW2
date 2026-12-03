typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct { int mode;u8 rest[36]; } Display40;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#endif
extern u8 *_pgsDBuff;
extern int _bPCRTCBlur;
extern unsigned int _uiFrameNum;
void g_SetBlurPCRTC__Fi(int enable) {
    Display40 *p=(Display40 *)_pgsDBuff;
    _bPCRTCBlur=enable;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {Display40*end=p+2;do{p->mode&=~1;p++;}while((__INTPTR_TYPE__)p<(__INTPTR_TYPE__)end);}
#else
    {Display40*end=p+2;do{p->mode&=~1;p++;}while((int)p<(int)end);}
#endif
    _uiFrameNum=0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if(!enable) r_display_word(R_DW_WB_ON,0);   /* PC: the renderer's display (port/src/display.c) */
#else
    if(!enable) *(volatile u64 *)0x120000d0=0;
#endif
}
