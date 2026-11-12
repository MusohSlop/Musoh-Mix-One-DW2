#include "050_memcard.h"

void MusouMCardKPutsEria(int custom, int language, int moji_size, int x, int y, int w, int h,
                         int inputx, int inputy)
{
    if (custom) {
        Mc2Data.language = language & 1;
        Mc2Data.moji_size = moji_size;
        Mc2Data.win_x = x;
        Mc2Data.win_y = y;
        Mc2Data.win_w = w;
        Mc2Data.win_h = h;
        Mc2Data.inputx = inputx;
        Mc2Data.inputy = inputy;
    } else {
        Mc2Data.language = 0;
        Mc2Data.moji_size = 16;
        Mc2Data.win_x = 300;
        Mc2Data.win_y = 64;
        Mc2Data.win_w = 320;
        Mc2Data.win_h = 64;
        Mc2Data.inputx = 196;
        Mc2Data.inputy = 236;
    }
}
