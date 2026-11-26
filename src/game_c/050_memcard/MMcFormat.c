#include "050_memcard.h"

int MMcFormat(int step)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state / 3;
    phase = Mc2Data.state - phase * 3;
    Mc2Format(phase);
    switch (phase) {
    case 0:
    case 1:
        break;
    case 2:
        switch (step) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
        case 4:
        case 5:
#if DW2_REGION >= DW2_REGION_US
        case 6:
#endif
            if (CardResult(card) >= 0) {
                Mc2Data.state = 3;
            } else {
                Mc2Data.message2 = 8;
                MusouMCardKPuts();
            }
            return PlainResult();
        }
        break;
    }
    return 0;
}
