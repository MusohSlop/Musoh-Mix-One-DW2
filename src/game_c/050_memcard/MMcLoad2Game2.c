/* US-only (SLUS_200.79 0x28ff50): MMcLoadGame2 for the second save file, checksummed in gstatus2 (0x25830 bytes).
   Its checksum loop is a while loop (JP: do-while), and case 1 still reports MMcOpenSub step 2. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_card.h"

int MMcLoad2Game2(int mode)
{
    return dw2_card_load(mode, Mc2ExtGameLoadRead2);
}
#else
extern unsigned short gstatus2[0x25830 / 2];
extern int Mc2ExtGameLoadRead2(int);

/* Two 16-bit checksum words follow the save payload. */
enum { SavePayloadWords = 0x25820 / sizeof(unsigned short) };

static __inline__ int ValidSave(const unsigned short *image)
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
    while (p < end) {
        sum += *p++;
    }
    inv = (unsigned short)~sum;
    if (*end == sum && *check == inv)
        return 1;
    return 0;
}

int MMcLoad2Game2(int result)
{
    MC2DATA *card=&Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadRead2(phase);
    switch (phase) {
    case 0:
    case 1:
        break;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            if (CardResult(card) >= 0) {
                if (!ValidSave(gstatus2)) Mc2Data.result = -5;
            }
            return PlainResult();
        case 1:
            MMcOpenSub(2);
            if (CardResult(card) >= 0) {
                if (!ValidSave(gstatus2)) {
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
        case 6:
            return 0;
        }
    }
    return 0;
}
#endif
#endif
