#include "006_cdlib.h"

void SectorReadListCallback(void)
{
    SecReadList *entry;
    int status;

    if (gSecReadListCnt > gSecReadListNow) {
        entry = &gSecReadList[gSecReadListNow];
        status = kSndWrapBGMstatus();
        switch (entry->state) {
        case 2:
            if (status & 1) {
                if (status & 8) {
                    goto unlock;
                }
                gLockTime++;
                if (gLockTime < 16) {
                    return;
                }
            }
            entry->state = 0;
            break;
        case 0:
            if (status & 8) {
                gLockTime = 0;
                entry->state = 2;
                break;
            }
            if (status & 1) {
                kSndWrapBGMlock();
            }
            entry->state = 1;
            break;
        case 1:
            if ((status & 9) == 1) {
                return;
            }
            if (sceCdRead(entry->sector, entry->count, *entry->buffer, &gCdRMode) != 1) {
                return;
            }
            gLockTime = 0;
            entry->state = 3;
            break;
        case 3:
            if (status & 1) {
                gLockTime++;
            }
            if (sceCdSync(1)) {
                return;
            }
            if (!sceCdGetError()) {
                entry->state = 4;
                gSecReadListNow++;
            unlock:
                kSndWrapBGMunlock();
                gLockTime = 0;
                return;
            }
            entry->state = 2;
            break;
        case 4:
            break;
        case 5:
            gSecReadListNow++;
            if (gSecReadListNow >= gSecReadListCnt) {
                gSecReadListNow = 0;
                gSecReadListCnt = 0;
            }
            break;
        }
    }
}
