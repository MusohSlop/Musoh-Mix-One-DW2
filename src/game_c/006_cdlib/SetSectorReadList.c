#include "006_cdlib.h"

int SetSectorReadList(int sector, int count, void **buffer)
{
    SecReadList *entry;

    if (gSecReadListCnt == gSecReadListNow) {
        gSecReadListCnt = 0;
        gSecReadListNow = 0;
    }
    if (gSecReadListCnt < 256) {
        entry = &gSecReadList[gSecReadListCnt];
        entry->state = 2;
        entry->sector = sector + gDataSector[0];
        entry->buffer = buffer;
        entry->count = count;
        *buffer = pMemAlign(64, count << 11);
        gSecReadListCnt++;
        return 1;
    }
    return 0;
}
