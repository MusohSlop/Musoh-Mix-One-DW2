#include "050_memcard.h"
#include "region.h"
/* EU (SLES_500.57): the default message window sits 20 lines lower. */
#if DW2_REGION >= DW2_REGION_EU
#define MC2_WIN_Y_EU 84
#elif DW2_REGION >= DW2_REGION_US
#define MC2_WIN_Y_EU 64
#else
#define MC2_WIN_Y_EU 64
#endif

void MCardEndGame(void)
{
    Mc2Data.language = 0;
    Mc2Data.moji_size = 16;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.moji_pitch = MC2_MOJI_PITCH;
#endif
    Mc2Data.win_x = MC2_WIN_X;
    Mc2Data.win_y = MC2_WIN_Y_EU;
    Mc2Data.win_w = MC2_WIN_W;
    Mc2Data.win_h = 64;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = 236;
    InpYNClose();
    if (Mc2Data.handle != -1) {
        sceMcClose(Mc2Data.handle);
        sceMcSync(0, &Mc2Data.command, &Mc2Data.result);
        Mc2Data.handle = -1;
    }
    if (Mc2Data.work) {
        free(Mc2Data.work);
        Mc2Data.work = 0;
    }
}
