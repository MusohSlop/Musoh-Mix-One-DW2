#include "050_memcard.h"

static __inline__ void ClearSlots(void)
{
    int *b = Mc2Data.second;
    int *a = Mc2Data.first;
    int i;
    for (i = MC2_FILES - 1; i >= 0; i--) {
        *a++ = 0;
        *b++ = 0;
    }
}

static inline int ShowMessage(int message){MC2DATA *card=&Mc2Data;card->message2=message;MusouMCardKPuts();return CardResult(card);}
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
            return ShowMessage(24);
        }
        return 0;
    case -2:
        switch (step) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            return ShowMessage(4);
        case 2:
            Mc2Data.state = 6;
            Mc2Data.message2 = 4;
            MusouMCardKPuts();
            return 0;
        }
        return 0;
    }
    if (PlainResult() < -10) {
        MC2DATA *card=&Mc2Data;
        switch (card->type) {
        case 1:
            card->message2 = 2;
            MusouMCardKPuts();
            return CardResult(card);
        case 3:
            card->message2 = 3;
            MusouMCardKPuts();
            return CardResult(card);
        case 0:
        case 2:
        default:
            card->message2 = 1;
            MusouMCardKPuts();
            return CardResult(card);
        }
    }
    return PlainResult();
}
