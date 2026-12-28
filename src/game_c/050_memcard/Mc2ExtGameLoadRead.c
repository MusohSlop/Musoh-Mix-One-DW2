#include "050_memcard.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameLoadRead(int step)
{
    return dw2_card_read(step, musou_loadp, sizeof *musou_loadp, DW2_CARD_PROFILE_PAYLOAD);
}
#else
/* Checksum over the first 0x1f98 bytes: stored sum and its complement follow. */
static __inline__ int ValidSave(unsigned short *data)
{
    unsigned short *end = (unsigned short *)((char *)data + 0x1f98);
    unsigned short *check = (unsigned short *)((char *)data + 0x1f9a);
    unsigned short *p;
    unsigned short sum;
    int inv;

    if (data >= end)
        return 0;
    p = data;
    sum = 0;
    do {
        sum += *p++;
    } while (p < end);
    inv = (unsigned short)~sum;
    if (*end == sum && *check == inv)
        return 1;
    return 0;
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
#endif
