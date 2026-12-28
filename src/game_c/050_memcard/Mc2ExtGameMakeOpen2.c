/* US-only (SLUS_200.79 0x28b960): Mc2ExtGameMakeOpen for the second save file (gstatus2 copied to the work buffer). */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int Mc2ExtGameMakeOpen2(int step)
{
    return dw2_card_open_save(step, file2name, gstatus2, sizeof gstatus2, MC2_WORK_BYTES);
}
#else
extern char *file2name;
/* 0x25830-byte second save image (US .data). */
typedef struct { unsigned int w[0x25830 / 4]; } GSTATUS2;
extern GSTATUS2 gstatus2;

int Mc2ExtGameMakeOpen2(int step)
{
    int result = 0;
    int i;
    MC2DATA *card;
    switch (step) {
    case 0:
        if (!Mc2Data.work) {
            Mc2Data.work = memalign(64, MC2_WORK_BYTES);
        }
        *(GSTATUS2 *)Mc2Data.work = gstatus2;
        Mc2Data.pending = 0;
        Mc2Data.command = 0;
        Mc2Data.result = -10;
        i = 0;
        do {
            i++;
            result = sceMcOpen(Mc2Data.port, Mc2Data.slot, file2name, 0x202);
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
