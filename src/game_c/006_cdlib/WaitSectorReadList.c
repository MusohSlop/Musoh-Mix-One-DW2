#include "006_cdlib.h"

void WaitSectorReadList(void)
{
    int done;

    do {
        wait_vsync();
        kSndWrapFlush(0);
        if (g_bSoftReset) {
            StopSectorReadList();
            return;
        }
        done = 1;
        if (gSecReadListCnt > gSecReadListNow) {
            done = 0;
        }
    } while (!done);
}
