#include "050_memcard.h"

void McExit(void)
{
    free(musou_loadp);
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
