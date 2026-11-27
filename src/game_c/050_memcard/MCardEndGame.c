#include "050_memcard.h"
#include "region.h"
void MCardEndGame(void)
{
    Mc2Data.language = 0;
    Mc2Data.moji_size = MC2_MOJI_SIZE;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.moji_pitch = MC2_MOJI_PITCH;
#endif
    Mc2Data.win_x = MC2_WIN_X;
    Mc2Data.win_y = MC2_WIN_Y;
    Mc2Data.win_w = MC2_WIN_W;
    Mc2Data.win_h = MC2_WIN_H;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = MC2_INPUT_Y;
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
