#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FB_DH (env->display.bits.dh>>1)
#else
#define FB_DH env->display.bits.dh
#endif
typedef unsigned long long u64;
typedef struct {unsigned enabled:1;unsigned pad:7;unsigned alpha:8;unsigned rest:16;char tail[36];} Config;
typedef union {u64 value;struct {unsigned dx:12,dy:11,magh:4,magv:2,pad:3,dw:12,dh:11,pad2:9;} bits;} Display;
typedef struct {union {u64 value;struct {unsigned base:9,pad:23,high;} bits;} buffer;Display display;} DispEnv;
extern Config*gpDBuffPtr;extern int giDispFrame,FeedBackID;extern DispEnv Crtc1DispEnv[2][2];
/* FAKEMATCH: (tag only) the volatile casts are GS privileged-register writes (DISPFB/DISPLAY), carried unchanged from the legacy unit. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
/* PC: screen 0 (the picture the feedback blends back) and the write-back, as the renderer's display (port/src/display.c) */
void SetFeedBack(int enabled,int alpha)
{
    Config*c=gpDBuffPtr+giDispFrame;int next;DispEnv*env;
    c->enabled=enabled;c->alpha=alpha;
    if(enabled){
        env=&Crtc1DispEnv[FeedBackID][giDispFrame];
        r_display_word(R_DW_BUFFER0,env->buffer.value);
        r_display_word(R_DW_RECT0,env->display.value);
    }
    next=FeedBackID^1;env=&Crtc1DispEnv[next][giDispFrame];
    r_display_word(R_DW_WB_BUFFER,(env->buffer.bits.base<<5)|0x428000);
    r_display_word(R_DW_WB_RECT,(u64)(env->display.bits.dx+8)|((u64)(env->display.bits.dy>>1)<<12)|((u64)env->display.bits.magh<<23)|((u64)env->display.bits.magv<<27)|((u64)env->display.bits.dw<<32)|((u64)(FB_DH)<<44));
    r_display_word(R_DW_WB_ON,1);
    if(giDispFrame)FeedBackID=next;
}
#else
void SetFeedBack(int enabled,int alpha){Config*c=gpDBuffPtr+giDispFrame;int next;DispEnv*env;c->enabled=enabled;c->alpha=alpha;if(enabled){env=&Crtc1DispEnv[FeedBackID][giDispFrame];*(volatile u64*)0x12000070=env->buffer.value;*(volatile u64*)0x12000080=env->display.value;}next=FeedBackID^1;env=&Crtc1DispEnv[next][giDispFrame];*(volatile u64*)0x120000b0=(env->buffer.bits.base<<5)|0x428000;*(volatile u64*)0x120000c0=(u64)(env->display.bits.dx+8)|((u64)(env->display.bits.dy>>1)<<12)|((u64)env->display.bits.magh<<23)|((u64)env->display.bits.magv<<27)|((u64)env->display.bits.dw<<32)|((u64)(FB_DH)<<44);*(volatile u64*)0x120000d0=1;if(giDispFrame)FeedBackID=next;}
#endif
