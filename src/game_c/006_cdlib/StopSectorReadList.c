#include "006_cdlib.h"

void StopSectorReadList(void)
{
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
