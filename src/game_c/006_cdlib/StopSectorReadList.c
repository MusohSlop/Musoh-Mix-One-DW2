#include "006_cdlib.h"

void StopSectorReadList(void)
{
    /* The original reads gSecReadListNow on entry and never uses the value (the dead
       load at 0x20dd4c); with the route-B volatile qualifier only such a read reproduces it. */
    int now = gSecReadListNow;
    SecReadList *entry;
    int i;

    if (kSndWrapBGMstatus() & 8) {
        while (!sceCdBreak()) {
        }
        kSndWrapBGMunlock();
    }
    entry = gSecReadList;
    for (i = 0; i < gSecReadListCnt; i++, entry++) {
        if (*entry->buffer) {
            free(*entry->buffer);
        }
        entry->state = 5;
    }
    gSecReadListNow = 0;
    gSecReadListCnt = 0;
}
