#include "050_memcard.h"

static __inline__ int FreeTrue(void)
{
    if (Mc2Data.free_true) {
        return Mc2Data.free_true;
    }
    return Mc2Data.free;
}

void MusouMCardGameStart(void)
{
    int retry;
    retry = 1;
    while (retry) {
        MusouMCardGameStartInit();
        while (Mc2Data.state < MC2_STATE_END) {
            if (mmc_func00[Mc2Data.state / 3]) {
                if (mmc_func00[Mc2Data.state / 3](0) < 0) break;
            } else {
                Mc2Data.state = (Mc2Data.state / 3 + 1) * 3;
            }
        }
        if (Mc2Data.state == MC2_STATE_END) {
            MusouLoadPLoad(0);
            retry = 0;
        } else if (Mc2Data.type == 2 && Mc2Data.formatted == 1
                   && FreeTrue() < MC2_SAVE_CLUSTERS) {
            retry = !MusouMCardGameStartKakunin();
        } else {
            *musou_loadp = gstatus;
            OptionDataPreparation();
            retry = 0;
        }
        {
            MC2DATA *card = &Mc2Data;
            if (card->handle != -1) {
                sceMcClose(card->handle);
                sceMcSync(0, &card->command, &card->result);
                card->handle = -1;
            }
            if (card->work) {
                free(card->work);
                card->work = 0;
            }
        }
    }
}
