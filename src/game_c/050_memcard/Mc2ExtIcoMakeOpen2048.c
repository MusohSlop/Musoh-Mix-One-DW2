/* US-only (SLUS_200.79 0x289d90): Mc2ExtIcoMakeOpen reading 2 icon sectors, clearing Mc2Data.us_extra[0]. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US

int Mc2ExtIcoMakeOpen2048(int step)
{
    int result = 0;
    int i;
    MC2DATA *card;
    switch (step) {
    case 0:
        if (Mc2Data.work) {
            free(Mc2Data.work);
            Mc2Data.work = 0;
        }
        Mc2Data.work = sec_read(lkpos[musou_loadp->flags & 3][0], 2);
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        Mc2Data.us_extra[0] = 0;
        i = 0;
        do {
            i++;
            result = sceMcOpen(Mc2Data.port, Mc2Data.slot, iconname, 0x202);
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
        break;
    case 2:
        break;
    }
    return result;
}
#endif
