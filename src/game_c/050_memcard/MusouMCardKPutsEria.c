#include "050_memcard.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
void MusouMCardKPutsEria(int custom, int language, int moji_size, int moji_pitch, int x, int y,
                         int w, int h, int inputx, int inputy)
#else
void MusouMCardKPutsEria(int custom, int language, int moji_size, int x, int y, int w, int h,
                         int inputx, int inputy)
#endif
{
    if (custom) {
#if DW2_REGION >= DW2_REGION_US
        Mc2Data.language = 0;
        Mc2Data.moji_size = moji_size;
        Mc2Data.moji_pitch = moji_pitch;
#else
        Mc2Data.language = language & 1;
        Mc2Data.moji_size = moji_size;
#endif
        Mc2Data.win_x = x;
        Mc2Data.win_y = y;
        Mc2Data.win_w = w;
        Mc2Data.win_h = h;
        Mc2Data.inputx = inputx;
        Mc2Data.inputy = inputy;
    } else {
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
    }
}
