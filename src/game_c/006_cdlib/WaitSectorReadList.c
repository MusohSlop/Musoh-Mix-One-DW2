#include "006_cdlib.h"

void WaitSectorReadList(void)
{
    unsigned int finished;

    do {
        wait_vsync();
        kSndWrapFlush(0);
        if (g_bSoftReset) {
            StopSectorReadList();
            return;
        }
        {
            int queued = gSecReadListCnt;
            int completed = gSecReadListNow;

            finished = 0;
            if (completed >= queued)
                finished = 1;
        }
    } while (!finished);
}
