#include "135_OpeningManager.h"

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
        g_pDmaVif = sceDmaGetChan(1);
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
        sceGsSyncV(0);
        ClearScreen(0);
        g_nVSyncCount = 1;
        g_nVSyncHandlerID = AddIntcHandler(2, VSyncStartHandler, 0);
        g_InitPCRTC(&g_gsDBuff);
        return 1;
    }
}
