#include "003_system.h"
#include "194_graphdev.h"

typedef struct GsStatus { char pad[0x15e0]; int offset_x; int offset_y; } GsStatus;
extern GsStatus gstatus;
extern int sceGsSyncV(int);
extern void sceGsSetDefDBuffDc(sceGsDBuffDc *, short, short, short, short, short, short);
extern void FlushCache(int);

void SetGraphicMode(int width, int height, int psm, int ffmode)
{
    sceGsDBuffDc *buffer;

    sceGsSyncV(0);
    sceGsSyncV(0);
    giVSyncCnt = (*(volatile u64 *)0x12001000 >> 13) & 1;
    gResH = width;
    gResV = height;
    sceGsFFMode = ffmode;
    gInterraceMode = ffmode;
    gResV_div = (gInterraceMode ^ 1) ? 1 : 2;
    gScreenX = 0x800 - gResH / 2;
    gScreenY = 0x800 - gResV / 2;
    sceGsSetDefDBuffDc((sceGsDBuffDc *)gpDBuffPtr, psm, width, height, 2, 50, 1);
    if (ffmode == 0) {
        unsigned char zpsm;
        int w, h; int fbp; long lfbp;
        u64 dh;
        sceGsDBuffDc *frame;

        buffer = (sceGsDBuffDc *)gpDBuffPtr;
        w = (width + 63) / 64 * 64;
        zpsm = (unsigned char)(buffer->draw01.zbuf1 >> 24);
        if (zpsm & 2)
            h = (height + 63) / 64;
        else
            h = (height + 31) / 32;
        frame = (sceGsDBuffDc *)gpDBuffPtr;
        fbp = (int)(frame->draw01.zbuf1 & 0x1ff) + (((w * 32) * h) / 2048);
        lfbp = fbp;
        frame->draw01.frame1 = (frame->draw01.frame1 & ~0x1ffUL) | (fbp & 0x1ff);
        dh = (u64)((height - 1) & 0x7ff) << 44;
        frame->disp[1].display = (frame->disp[1].display & 0xff800fffffffffffUL) | dh;
        frame->disp[0].display = (frame->disp[0].display & 0xff800fffffffffffUL) | dh;
        frame->disp[1].dispfb = (frame->disp[1].dispfb & ~0x1ffUL) | (lfbp & 0x1ff);
        frame->draw02.frame2 = (frame->draw02.frame2 & ~0x1ffUL) | (lfbp & 0x1ff);
    }
    {
        Config *disp;
        int i, w, h;
        w = gstatus.offset_x * 4 + 636;
        disp = gpDBuffPtr;
        h = gstatus.offset_y / 2 * 2 + 50;
        for (i = 0; i < 2; i++) {
            disp[i].dx = w;
            disp[i].dy = h;
        }
    }
    FlushCache(0);
}
