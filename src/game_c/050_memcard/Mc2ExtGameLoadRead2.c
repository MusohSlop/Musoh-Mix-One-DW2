/* US-only (SLUS_200.79 0x28c320): Mc2ExtGameLoadRead for the second save file: 0x25830 bytes read,
   checksummed over 0x25820 and copied to gstatus2. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameLoadRead2(int step)
{
    return dw2_card_read(step, gstatus2, sizeof gstatus2, DW2_CARD_BATTLE_PAYLOAD);
}
#else
extern unsigned short gstatus2[0x25830 / 2];

/* Checksum over the first 0x25820 bytes: stored sum and its complement follow. */
static __inline__ int ValidSave(unsigned short *data)
{
    unsigned short *end = (unsigned short *)((char *)data + 0x25820);
    unsigned short *check = (unsigned short *)((char *)data + 0x25822);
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

int Mc2ExtGameLoadRead2(int step)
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
            result = sceMcRead(Mc2Data.handle, Mc2Data.work, 0x25830);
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
            memcpy(gstatus2, Mc2Data.work, 0x25830);
        }
        break;
    }
    return result;
}
#endif
#endif
