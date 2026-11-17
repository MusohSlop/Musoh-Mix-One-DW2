#include "003_system.h"

/* Partial register views; untouched middle/upper fields retain their bits. */
typedef union GsModeReg {
    u64 raw;
    struct { u64 fbp:9, reserved0:15, psm:8, reserved1:32; } frame;
    struct { u64 prefix:44, dh:11, reserved:9; } display;
} GsModeReg;

typedef struct GsStatus { char pad[0x15e0]; int offset_x; int offset_y; } GsStatus;
extern GsStatus gstatus;
extern short sceGsFFMode;
extern int sceGsSyncV(int);
extern void sceGsSetDefDBuffDc(Config *, short, short, short, int, int, int);
extern void FlushCache(int);

void SetGraphicMode(int width, int height, int psm, int ffmode)
{
    GsModeReg *regs;
    Config *disp;
    int w, h, fbp;
    u64 dh;

    sceGsSyncV(0);
    sceGsSyncV(0);
    giVSyncCnt = (*(volatile u64 *)0x12001000 >> 13) & 1;
    gResH = width;
    gResV = height;
    gInterraceMode = ffmode;
    sceGsFFMode = ffmode;
    gResV_div = (gInterraceMode ^ 1) ? 1 : 2;
    gScreenX = 0x800 - gResH / 2;
    gScreenY = 0x800 - gResV / 2;
    sceGsSetDefDBuffDc(gpDBuffPtr, psm, width, height, 2, 50, 1);
    if (ffmode == 0) {
        regs = (GsModeReg *)gpDBuffPtr;
        w = (width + 63) / 64 * 64;
        if (regs[14].frame.psm & 2)
            h = (height + 63) / 64;
        else
            h = (height + 31) / 32;
        fbp = (int)regs[14].frame.fbp + ((w * (h << 5)) >> 11);
        regs[8].display.dh = height - 1;
        regs[12].frame.fbp = fbp;
        regs[28].frame.fbp = fbp;
        regs[7].frame.fbp = (u64)fbp;
        regs[3].display.dh = height - 1;
    }
    {
        int i;
        disp = gpDBuffPtr;
        w = gstatus.offset_x * 4 + 636;
        h = gstatus.offset_y / 2 * 2 + 50;
        for (i = 0; i < 2; i++) {
            disp[i].dx = w;
            disp[i].dy = h;
        }
    }
    FlushCache(0);
}
