#include "050_memcard.h"

void MCardEndGame(void)
{
    Mc2Data.language = 0;
    Mc2Data.x = 16;
    Mc2Data.y = 300;
    Mc2Data.width = 64;
    Mc2Data.height = 320;
    Mc2Data.margin = 64;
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
