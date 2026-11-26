/* US-only (SLUS_200.79 0x28c090): Mc2ExtGameLoadOpen for the second save file. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
extern char *file2name;

int Mc2ExtGameLoadOpen2(int step)
{
    int result = 0;
    int i;
    MC2DATA *card;
    switch (step) {
    case 0:
        if (!Mc2Data.work) {
            Mc2Data.work = memalign(64, MC2_WORK_BYTES);
        }
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        i = 0;
        do {
            i++;
            result = sceMcOpen(Mc2Data.port, Mc2Data.slot, file2name, 1);
            if (!result) break;
        } while (i < 2);
        if (result) {
            Mc2Data.state += 2;
            Mc2Data.result = -11;
        } else {
            Mc2Data.state++;
        }
        return result;
    case 1:
        if (SyncMemoryCard() == 1) {
            if (PlainResult() < 0 && Mc2Data.retries < 2) {
                Mc2Data.retries++;
                Mc2Data.state--;
            } else {
                card = &Mc2Data;
                card->retries = 0;
                Mc2Data.state++;
                if (CardResult(card) >= 0) {
                    Mc2Data.handle = HandleResult();
                } else {
                    Mc2Data.handle = -1;
                }
            }
        }
        return result;
    case 2:
        break;
    }
    return result;
}
#endif
