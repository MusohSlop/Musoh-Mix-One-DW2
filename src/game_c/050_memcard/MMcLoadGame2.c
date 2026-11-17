#include "050_memcard.h"

/* Checksum over the first 0x1f98 bytes: stored sum and its complement follow. */
static __inline__ int ValidSave(unsigned short *data)
{
    unsigned short *end = (unsigned short *)((char *)data + 0x1f98);
    unsigned short *check = (unsigned short *)((char *)data + 0x1f9a);
    int ok = 0;
    if (data < end) {
        unsigned short *p = data;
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
                if (!ValidSave((unsigned short*)musou_loadp)) Mc2Data.result = -5;
            }
            return PlainResult();
        case 1:
            MMcOpenSub(2);
            if (CardResult(card) >= 0) {
                if (!ValidSave((unsigned short*)musou_loadp)) {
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
