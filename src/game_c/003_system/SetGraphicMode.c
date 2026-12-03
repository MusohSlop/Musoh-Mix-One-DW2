#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DISP_Y0 72
#else
#define DW2_DISP_Y0 50
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DISP_X0 656
#else
#define DW2_DISP_X0 636
#endif
#include "003_system.h"
#include "194_graphdev.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#endif

typedef struct GsStatus { char pad[0x15e0]; int offset_x; int offset_y; } GsStatus;
extern GsStatus gstatus;
extern int sceGsSyncV(int);
extern void sceGsSetDefDBuffDc(sceGsDBuffDc *, short, short, short, short, short, short);
extern void FlushCache(int);
typedef struct { u_long DX:12; u_long DY:11; u_long MAGH:4; u_long MAGV:2; u_long p0:3; u_long DW:12; u_long DH:11; u_long p1:9; } GsDisplayF;
typedef struct { u_long FBP:9; u_long FBW:6; u_long PSM:5; u_long p0:12; u_long DBX:11; u_long DBY:11; u_long p1:10; } GsDispfbF;
typedef struct { u_long FBP:9; u_long p0:7; u_long FBW:6; u_long p1:2; u_long PSM:6; u_long p2:2; u_long FBMSK:32; } GsFrameF;
typedef struct { u_long ZBP:9; u_long p0:15; u_long PSM:4; u_long p1:4; u_long ZMSK:1; u_long p2:31; } GsZbufF;
typedef struct { u_long pmode; u_long smode2; GsDispfbF dispfb; GsDisplayF display; u_long bgcolor; } GsDispEnvF;
typedef struct { GsFrameF frame1; u_long frame1addr; GsZbufF zbuf1; u_long rest[13]; } GsDrawEnv1F;
typedef struct { GsFrameF frame2; u_long frame2addr; u_long rest[14]; } GsDrawEnv2F;
typedef struct { GsDispEnvF disp[2]; u_long giftag0[2]; GsDrawEnv1F draw01; GsDrawEnv2F draw02; } GsDBuffDcF;


void SetGraphicMode(int width, int height, int psm, int ffmode)
{
    sceGsDBuffDc *buffer;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the renderer's display and the game's double buffer (port/src/display.c) */
    r_vsync();
    r_vsync();
    giVSyncCnt = r_display_field();
#else
    sceGsSyncV(0);
    sceGsSyncV(0);
    giVSyncCnt = (*(volatile u64 *)0x12001000 >> 13) & 1;
#endif
    gResH = width;
    gResV = height;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_display_frame_mode = ffmode;
#else
    sceGsFFMode = ffmode;
#endif
    gInterraceMode = ffmode;
    gResV_div = (gInterraceMode ^ 1) ? 1 : 2;
    gScreenX = 0x800 - gResH / 2;
    gScreenY = 0x800 - gResV / 2;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_dbuff_init(gpDBuffPtr, psm, width, height, 2, 50, 1);
#else
    sceGsSetDefDBuffDc((sceGsDBuffDc *)gpDBuffPtr, psm, width, height, 2, 50, 1);
#endif
    if (ffmode == 0) {
        unsigned char zpsm;
        int w, h; long fbp;
        u64 dh, mk;
        GsDBuffDcF *frame;
        int t4; int hs;

        buffer = (sceGsDBuffDc *)gpDBuffPtr;
        w = (width + 63) / 64 * 64;
        zpsm = (unsigned char)(buffer->draw01.zbuf1 >> 24);
        /* FAKEMATCH: the hidden t4 divide keeps the original's 96-byte frame; hs = h * 32 in both arms
           puts the sll in each arm for sched2 and jump2 cross-jumps them back into one. */
        if (zpsm & 2) {
            t4 = (height + 63) / 64 * 4, h = t4 / 4;
            hs = h * 32;
        } else {
            h = (height + 31) / 32;
            hs = h * 32;
        }
        frame = (GsDBuffDcF *)gpDBuffPtr;
        {
            int z, off;

            off = (w * hs) >> 11;
            /* FAKEMATCH: zero-byte asms (edetach profile: kept out of sched1, re-attached for allocation);
               they lengthen dh's life so frame2 wins t0 in local-alloc, as in the original. */
            __asm__("" : "+r"(off));
            z = frame->draw01.zbuf1.ZBP;
            /* FAKEMATCH: double ref on z, see above. */
            __asm__("" : "+r"(z), "+r"(z));
            fbp = z + off;
        }
        frame->draw01.frame1.FBP = fbp;
        /* FAKEMATCH: second writer of frame for sched2 order. */
        __asm__("" : "+r"(frame));
        frame->draw02.frame2.FBP = fbp;
        frame->disp[1].dispfb.FBP = (int)fbp;
        frame->disp[0].display.DH = height - 1;
        frame->disp[1].display.DH = height - 1;
        /* FAKEMATCH: second writer of frame for sched2 order. */
        __asm__("" : "+r"(frame));
    }
    {
        Config *disp;
        int i, w, h;
        w = gstatus.offset_x * 4 + DW2_DISP_X0;
        disp = gpDBuffPtr;
        h = gstatus.offset_y / 2 * 2 + DW2_DISP_Y0;
        for (i = 0; i < 2; i++) {
            disp[i].dx = w;
            disp[i].dy = h;
        }
    }
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
}
