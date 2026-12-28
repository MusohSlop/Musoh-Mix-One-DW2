/* US-only (SLUS_200.79 0x28aab0): Mc2ExtGameMakeOpen with a fresh 4096-byte work copy of musou_loadp
   (the old buffer is freed first), clearing Mc2Data.us_extra[0]. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameMakeOpen2048(int step)
{
    return dw2_card_open_save(step, filename, musou_loadp, sizeof *musou_loadp, DW2_CARD_PAGE_BYTES);
}
#else
typedef struct { unsigned int w[4096 / 4]; } MC_BLOCK2048;

int Mc2ExtGameMakeOpen2048(int step)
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
        Mc2Data.work = memalign(64, 4096);
        /* musou_loadp is read as a void * (the type of Mc2Data.work): the shared alias set keeps
           its load ahead of the work store, as in the original. */
        *(MC_BLOCK2048 *)Mc2Data.work = *(MC_BLOCK2048 *)*(void **)&musou_loadp;
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        Mc2Data.us_extra[0] = 0;
        i = 0;
        do {
            i++;
            result = sceMcOpen(Mc2Data.port, Mc2Data.slot, filename, 0x202);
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
#endif
