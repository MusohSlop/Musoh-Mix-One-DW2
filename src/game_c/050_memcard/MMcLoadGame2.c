#include "050_memcard.h"

/* Two 16-bit checksum words follow the save payload. */
enum { SavePayloadWords = 0x1f98 / sizeof(unsigned short) };

static __inline__ int ValidSave(const MUSOU_SAVE *image)
{
    const unsigned short *data = (const unsigned short *)image;
    const unsigned short *end = data + SavePayloadWords;
    const unsigned short *check = data + SavePayloadWords + 1;
    int ok = 0;
    if (data < end) {
        const unsigned short *p = data;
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
            return 0;
        }
    }
    return 0;
}
