#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define PCRTC_FEEDBACK_DISP 0x01429e00
#elif DW2_REGION >= DW2_REGION_US
#define PCRTC_FEEDBACK_DISP 0x01429a40
#else
#define PCRTC_FEEDBACK_DISP 0x01429a40
#endif
typedef unsigned long long u_long64;

/* GS DISPFB / DISPLAY register pair of one frame buffer. */
typedef struct DispRegs {
    u_long64 dispfb;
    union {
        u_long64 value;
        unsigned int words[2];
        struct {
            unsigned int DX : 12, DY : 11, MAGH : 4, MAGV : 2, pad29 : 3;
            unsigned int DW : 12, DH : 11, pad55 : 9;
        } f;
    } display;
} DispRegs;

typedef struct DisplayInfo {
    int width, height;
} DisplayInfo;

/* Double-buffer entry (40 bytes); bit 0 of the first word enables the blend. */
typedef union DBuffEntry {
    struct { unsigned int flags; unsigned int pad[9]; } fields;
    u_long64 words[5];
} DBuffEntry;

#define GS_DISPFB1   ((volatile u_long64 *)0x12000070)
#define GS_DISPLAY1  ((volatile u_long64 *)0x12000080)
#define GS_EXTBUF    ((volatile u_long64 *)0x120000b0)
#define GS_EXTDATA   ((volatile u_long64 *)0x120000c0)
#define GS_EXTWRITE  ((volatile u_long64 *)0x120000d0)

extern int _bPCRTCBlur;
extern unsigned int _uiFrameNum;
extern DBuffEntry *_pgsDBuff;
extern DisplayInfo *g_pDisplayInfo;
extern DispRegs sSysDisp1[];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: screen 0 and the write-back, as the renderer's display (port/src/display.c) */
#include "dw2_render.h"
void g_FeedBackPCRTC(int frame)
{
    if (!_bPCRTCBlur) {
        r_display_word(R_DW_WB_ON, 0);
        return;
    }
    if (_uiFrameNum == 2) {
        DBuffEntry *p;

        p = _pgsDBuff;
        DBuffEntry *end = p + 2;
        do { p->fields.flags |= 1; p++; } while ((__INTPTR_TYPE__)p < (__INTPTR_TYPE__)end);
    }
    r_display_word(R_DW_BUFFER0, sSysDisp1[frame].dispfb);
    r_display_word(R_DW_RECT0, sSysDisp1[frame].display.value);
    r_display_word(R_DW_WB_BUFFER, PCRTC_FEEDBACK_DISP);
    unsigned int display = sSysDisp1[frame].display.words[0];
    u_long64 extdata = (u_long64)((display & 0xfff) + 8);
    extdata |= (u_long64)(g_pDisplayInfo->height - 1) << 44;
    u_long64 width_field = 0x01800000 | ((u_long64)(g_pDisplayInfo->width - 1) << 32);
    extdata |= width_field;
    extdata |= (u_long64)((display >> 13) & 0x3ff) << 12;
    r_display_word(R_DW_WB_RECT, extdata);
    r_display_word(R_DW_WB_ON, 1);
    _uiFrameNum++;
}
#else
void g_FeedBackPCRTC(int frame)
{
    if (!_bPCRTCBlur) {
        *GS_EXTWRITE = 0;
        return;
    }
    if (_uiFrameNum == 2) {
        DBuffEntry *p;

        p = _pgsDBuff;
        DBuffEntry *end = p + 2;
        do { p->fields.flags |= 1; p++; } while ((int)p < (int)end);
    }
    *GS_DISPFB1 = sSysDisp1[frame].dispfb;
    *GS_DISPLAY1 = sSysDisp1[frame].display.value;
    *GS_EXTBUF = PCRTC_FEEDBACK_DISP;
    unsigned int display = sSysDisp1[frame].display.words[0];
    u_long64 extdata = (u_long64)((display & 0xfff) + 8);
    extdata |= (u_long64)(g_pDisplayInfo->height - 1) << 44;
    u_long64 width_field = 0x01800000 | ((u_long64)(g_pDisplayInfo->width - 1) << 32);
    extdata |= width_field;
    extdata |= (u_long64)((display >> 13) & 0x3ff) << 12;
    *GS_EXTDATA = extdata;
    *GS_EXTWRITE = 1;
    _uiFrameNum++;
}
#endif
