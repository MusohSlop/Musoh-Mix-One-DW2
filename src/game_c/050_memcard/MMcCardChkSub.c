#include "050_memcard.h"

static __inline__ void ClearSlots(void)
{
    int *a = Mc2Data.first;
    int *b = Mc2Data.second;
    int i;
    for (i = 4; i >= 0; i--) {
        *a++ = 0;
        *b++ = 0;
    }
}

int MMcCardChkSub(int step, int mode)
{
    int phase = Mc2Data.state / 3;
    phase = Mc2Data.state - phase * 3;
    switch (step) {
    case 0:
    case 2:
        break;
    case 1:
        switch (InpYNRet()) {
        case 1:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 20;
            MusouMCardKPuts();
            return 0;
        case 2:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 23;
            MusouMCardKPuts();
            return -11;
        }
        break;
    case 3:
        switch (InpYNRet()) {
        case 1:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 18;
            MusouMCardKPuts();
            return 0;
        case 2:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 21;
            MusouMCardKPuts();
            return -11;
        }
        break;
    case 4:
        switch (InpYNRet()) {
        case 1:
            InpYNClose();
            MusouLoadPMake(mode);
            Mc2Data.state = 18;
            ClearSlots();
            return 0;
        case 2:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 22;
            MusouMCardKPuts();
            return -11;
        }
        break;
    case 5:
        switch (InpYNRet()) {
        case 1:
            InpYNClose();
            MusouLoadPMake(mode);
            Mc2Data.state = 18;
            ClearSlots();
            return 0;
        case 2:
            InpYNClose();
            Mc2Data.state++;
            Mc2Data.message = 22;
            MusouMCardKPuts();
            return -11;
        }
        break;
    }
    switch (PlainResult()) {
    case 0:
        switch (step) {
        case 0:
        case 2:
            Mc2Data.state++;
            return CardResult(&Mc2Data);
        case 1:
        case 3:
        case 4:
        case 5:
            Mc2Data.state = (Mc2Data.state / 3) * 3;
            Mc2GetInfo(0);
            return 0;
        }
        return 0;
    case -1:
        switch (step) {
        case 0:
        case 2:
            Mc2Data.state++;
            return 0;
        case 1:
        case 3:
        case 4:
        case 5:
            Mc2Data.message2 = 24;
            MusouMCardKPuts();
            return CardResult(&Mc2Data);
        }
        return 0;
    case -2:
        switch (step) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            Mc2Data.message2 = 4;
            MusouMCardKPuts();
            return CardResult(&Mc2Data);
        case 2:
            Mc2Data.state = 6;
            Mc2Data.message2 = 4;
            MusouMCardKPuts();
            return 0;
        }
        return 0;
    }
    if (PlainResult() < -10) {
        switch (Mc2Data.type) {
        case 1:
            Mc2Data.message2 = 2;
            MusouMCardKPuts();
            return CardResult(&Mc2Data);
        case 3:
            Mc2Data.message2 = 3;
            MusouMCardKPuts();
            return CardResult(&Mc2Data);
        case 2:
        default:
            Mc2Data.message2 = 1;
            MusouMCardKPuts();
            return CardResult(&Mc2Data);
        }
    }
    return PlainResult();
}
