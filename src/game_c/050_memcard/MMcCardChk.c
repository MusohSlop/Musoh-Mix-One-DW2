#include "050_memcard.h"

int MMcCardChk(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            Mc2Data.message = 0;
            MusouMCardKPuts();
            return 0;
        default:
            break;
        }
        break;
    case 1:
        break;
    case 2:
        switch (result) {
        case 0:
            Mc2Data.state++;
            if (GetMemoryCardResult(&Mc2Data) != -1) {
                return GetMemoryCardResult(&Mc2Data);
            }
            return 0;
        case 1:
            return MMcCardChkSub(0, 1);
        case 2:
        case 3:
        case 4:
        case 5:
            return MMcCardChkSub(2, result);
        default:
            break;
        }
        break;
    }
    return 0;
}
