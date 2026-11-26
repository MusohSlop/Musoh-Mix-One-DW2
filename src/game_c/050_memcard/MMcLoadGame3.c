#include "050_memcard.h"

int MMcLoadGame3(int result)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameLoadClose(phase);
    switch (phase) {
    case 0:
    case 1:
        return 0;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            return GetMemoryCardResult(card);
        case 1:
            return MMcOpenSub(3);
        case 2:
        case 3:
        case 4:
        case 5:
#if DW2_REGION >= DW2_REGION_US
        case 6:
#endif
            return 0;
        }
        break;
    }
    return 0;
}
