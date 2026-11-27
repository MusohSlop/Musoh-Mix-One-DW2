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
    }
}
