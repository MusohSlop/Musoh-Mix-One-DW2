#include "003_system.h"

typedef struct GsStatus { char pad[0x15e0]; int offset_x; int offset_y; } GsStatus;
extern GsStatus gstatus;
extern short sceGsFFMode;
extern int sceGsSyncV(int);
extern void sceGsSetDefDBuffDc(Config *, short, short, short, int, int, int);
extern void FlushCache(int);

void SetGraphicMode(int width, int height, int psm, int ffmode)
{
    u64 *regs;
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
        regs = (u64 *)gpDBuffPtr;
        w = (width + 63) / 64 * 64;
        if ((regs[14] >> 24) & 0xff & 2)
            h = (height + 63) / 64;
        else
            h = (height + 31) / 32;
        fbp = (int)(regs[14] & 0x1ff) + ((w * (h * 32)) >> 11);
        dh = (u64)((height - 1) & 0x7ff) << 44;
        regs[8] = (regs[8] & 0xff800fffffffffffULL) | dh;
        regs[12] = (regs[12] & ~0x1ffULL) | (fbp & 0x1ff);
        regs[28] = (regs[28] & ~0x1ffULL) | (fbp & 0x1ff);
        regs[7] = (regs[7] & ~0x1ffULL) | ((u64)fbp & 0x1ff);
        regs[3] = (regs[3] & 0xff800fffffffffffULL) | dh;
    }
    {
        int i;
        disp = gpDBuffPtr;
        for (i = 0; i < 2; i++) {
            disp[i].dx = gstatus.offset_x * 4 + 636;
            disp[i].dy = gstatus.offset_y / 2 * 2 + 50;
        }
    }
    FlushCache(0);
}
