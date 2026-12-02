#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_RES_V 256
#else
#define DW2_RES_V 216
#endif
#if DW2_REGION >= DW2_REGION_EU
#define DW2_GS_MODE 3
#else
#define DW2_GS_MODE 2
#endif
#include "003_system.h"
#include "194_graphdev.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#endif

extern sceGsDBuffDc gDBuff;
extern volatile unsigned char gbCrtBCol_R, gbCrtBCol_G, gbCrtBCol_B;
extern void sceGsResetGraph(short, short, short, short);
extern void sceGsSetDefDBuffDc(sceGsDBuffDc *, short, short, short, short, short, short);
extern void SetGsRegster(u64, u64);
extern void set_dimx(int);
extern void init_texture_buffer(void);

void set_main_graph(void)
{
    gResH = 640;
    gResV = DW2_RES_V;
    gInterraceMode = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    gpDBuffPtr = (Config *)&gDBuff;     /* PC: the same memory, not through the uncached mirror (native plan Step 9.3) */
#else
    gpDBuffPtr = (Config *)((int)&gDBuff | 0x20000000);
#endif
    gResV_div = (gInterraceMode ^ 1) ? 1 : 2;
    gScreenX = 0x800 - gResH / 2;
    gScreenY = 0x800 - gResV / 2;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the renderer's display and the game's double buffer (port/src/display.c) */
    r_display_reset(0, 1, DW2_GS_MODE, gInterraceMode);
    r_dbuff_init(gpDBuffPtr, 2, gResH, gResV, 2, 50, 1);
#else
    sceGsResetGraph(0, 1, DW2_GS_MODE, gInterraceMode);
    sceGsSetDefDBuffDc((sceGsDBuffDc *)gpDBuffPtr, 2, gResH, gResV, 2, 50, 1);
#endif
    {
        sceGsDBuffDc *buffer = (sceGsDBuffDc *)gpDBuffPtr;
        buffer->disp[0].pmode &= ~2;
        buffer->disp[1].pmode &= ~2;
    }
    SetGsRegster(20, 97);
    SetGsRegster(21, 97);
    set_dimx(0);
    {
        sceGsDBuffDc *buffer = (sceGsDBuffDc *)gpDBuffPtr;
        buffer->draw01.dthe |= 1;
        buffer->draw02.dthe |= 1;
        buffer->draw11.dthe |= 1;
        buffer->draw12.dthe |= 1;
    }
    init_texture_buffer();
    gClearColor = 0x3f80000080000000ULL;
    gbCrtOnFlag = 0;
    gbCrtBCol_R = 0;
    gbCrtBCol_G = 0;
    gbCrtBCol_B = 0;
}
