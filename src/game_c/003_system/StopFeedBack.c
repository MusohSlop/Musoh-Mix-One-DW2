#include "003_system.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"
#endif

void StopFeedBack(void)
{
    int i;
    Config *config = gpDBuffPtr;

    for (i = 0; i < 2; i++) {
        config[i].enabled = 0;
        config[i].alpha = 0;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_display_word(R_DW_WB_ON, 0);      /* PC: the renderer's display (port/src/display.c) */
#else
    *(volatile u64 *)0x120000d0 = 0;
#endif
}
