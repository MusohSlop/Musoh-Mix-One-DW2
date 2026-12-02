#include "135_OpeningManager.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#include "dw2_draw2d.h"
#endif
#if DW2_REGION >= DW2_REGION_EU
extern void g_SetBlurPCRTC(int);
#endif

CKzPad g_pad;

namespace {
    extern u_long128 *g_pDisplayList[2];
    extern int g_nVSyncHandlerID;
    extern int g_nVSyncCount;
    int InitScene();
    void InitGraphics(bool field, int mode, bool interlace);
    void ClearScreen(unsigned char value);      /* static in the original file */
    int VSyncStartHandler(int cause);           /* static in the original file */

    int InitOpening()
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        g_pDmaVif = (sceDmaChan *)d2_channel(1);   /* (PC: a control word nothing reads: port/src/draw2d.c) */
#else
        g_pDmaVif = sceDmaGetChan(1);
#endif
        g_pDmaVif->chcr.TTE = 1;
        g_pad.m_nRepeat = 90;
        if (!InitScene()) {
            return 0;
        }
        InitGraphics(0, 1, 1);
        g_pDisplayList[0] = (u_long128 *)memalign(16, 0x100000);
        if (!g_pDisplayList[0]) {
            return 0;
        }
        g_pDisplayList[1] = g_pDisplayList[0] + 0x8000;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        r_vsync();                              /* PC: the next vertical blank (port/src/platform.c) */
#else
        sceGsSyncV(0);
#endif
        ClearScreen(0);
        g_nVSyncCount = 1;
        g_nVSyncHandlerID = AddIntcHandler(2, VSyncStartHandler, 0);
        g_InitPCRTC(&g_gsDBuff);
#if DW2_REGION >= DW2_REGION_EU
        g_SetBlurPCRTC(0);                      /* SLES_500.57 */
#endif
        return 1;
    }
}
