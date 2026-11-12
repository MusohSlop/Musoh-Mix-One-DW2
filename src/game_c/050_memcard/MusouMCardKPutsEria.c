#include "050_memcard.h"

void MusouMCardKPutsEria(int custom, int language, int x, int y, int width, int height, int margin,
                         int inputx, int inputy)
{
    if (custom) {
        Mc2Data.language = language & 1;
        Mc2Data.x = x;
        Mc2Data.y = y;
        Mc2Data.width = width;
        Mc2Data.height = height;
        Mc2Data.margin = margin;
        Mc2Data.inputx = inputx;
        Mc2Data.inputy = inputy;
    } else {
        Mc2Data.language = 0;
        Mc2Data.x = 16;
        Mc2Data.y = 300;
        Mc2Data.width = 64;
        Mc2Data.height = 320;
        Mc2Data.margin = 64;
        Mc2Data.inputx = 196;
        Mc2Data.inputy = 236;
    }
}
