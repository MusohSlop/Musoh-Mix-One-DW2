#include "050_memcard.h"

/* Checksum over the first 0x1f98 bytes: stored sum and its complement follow. */
static __inline__ int ValidSave(unsigned short *data)
{
    unsigned short *end = (unsigned short *)((char *)data + 0x1f98);
    unsigned short *check = (unsigned short *)((char *)data + 0x1f9a);
    int ok = 0;
    if (data < end) {
        unsigned short *p = data;
        unsigned short sum = 0;
        unsigned short expected = *end;
        unsigned short inv;
        do {
            sum += *p++;
        } while (p < end);
        inv = ~sum;
        ok = expected == sum && *check == inv;
    }
    return ok;
}

int Mc2ExtGameLoadRead(int step)
{
    int result = 0;
    int i;
    switch (step) {
    case 0:
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        i = 0;
        do {
            i++;
            result = sceMcRead(Mc2Data.handle, Mc2Data.work, 8096);
            if (!result) break;
        } while (i < 2);
        if (result) {
            Mc2Data.state += 2;
            Mc2Data.result = -11;
        } else {
            Mc2Data.state++;
        }
        break;
    case 1:
        if (SyncMemoryCard() == 1) {
            if (PlainResult() < 0 && Mc2Data.retries < 2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                Mc2Data.retries = 0;
                Mc2Data.state++;
            }
        }
        break;
    case 2:
        if (PlainResult() >= 0 && ValidSave(Mc2Data.work)) {
            memcpy(musou_loadp, Mc2Data.work, 8096);
        }
        break;
    }
    return result;
}
