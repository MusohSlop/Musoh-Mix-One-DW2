#include "050_memcard.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int MMcLoadGame2(int mode)
{
    return dw2_card_load(mode, Mc2ExtGameLoadRead);
}
#else
/* Two 16-bit checksum words follow the save payload. */
enum { SavePayloadWords = 0x1f98 / sizeof(unsigned short) };

static __inline__ int ValidSave(const MUSOU_SAVE *image)
{
    const unsigned short *data = (const unsigned short *)image;
    const unsigned short *end = data + SavePayloadWords;
    const unsigned short *check = data + SavePayloadWords + 1;
    const unsigned short *p;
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

int MMcLoadGame2(int result)
{
    MC2DATA *card=&Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadRead(phase);
    switch (phase) {
    case 0:
    case 1:
        break;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            if (CardResult(card) >= 0) {
                if (!ValidSave(musou_loadp)) Mc2Data.result = -5;
            }
            return PlainResult();
        case 1:
            MMcOpenSub(2);
            if (CardResult(card) >= 0) {
                if (!ValidSave(musou_loadp)) {
                    Mc2Data.result = -5;
                    Mc2Data.message2 = 25;
                    MusouMCardKPuts();
                }
            }
            return PlainResult();
        case 2:
        case 3:
        case 4:
        case 5:
#if DW2_REGION >= DW2_REGION_US
        case 6:
#endif
            return 0;
        }
    }
    return 0;
}
#endif
