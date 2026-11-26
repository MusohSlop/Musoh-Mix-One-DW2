/* US-only (SLUS_200.79 0x28be60): Mc2ExtGameMakeClose for the second save file. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US

int Mc2ExtGameMakeClose2(int step)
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
            result = sceMcClose(Mc2Data.handle);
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
                MC2DATA *card = &Mc2Data;
                card->retries = 0;
                Mc2Data.state++;
                if (CardResult(card) == 0) {
                    Mc2Data.handle = -1;
                    if (Mc2Data.work) {
                        free(Mc2Data.work);
                        Mc2Data.work = 0;
                    }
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
