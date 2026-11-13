#include "006_cdlib.h"

int BlockSectorReadList(void)
{
    SecReadList *entry;
    int ok;
    int error;

    entry = &gSecReadList[gSecReadListNow];
    error = 0;
    ok = 1;
    while (gSecReadListNow < gSecReadListCnt) {
        do {
            while (sceCdRead(entry->sector, entry->count, *entry->buffer, &gCdRMode) != 1) {
            }
            do {
                SyncVSync();
                if (pad_tr & 8) {
                    ok = 0;
                    goto done;
                }
            } while (sceCdSync(1));
            error = sceCdGetError();
        done:
            if (!ok) {
                goto end;
            }
        } while (error);
        entry++;
        gSecReadListNow++;
    }
end:
    if (!ok) {
        StopSectorReadList();
    } else {
        gSecReadListNow = 0;
        gSecReadListCnt = 0;
    }
    return ok;
}
