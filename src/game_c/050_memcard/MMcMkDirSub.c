#include "050_memcard.h"

int MMcMkDirSub(int step)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (step) {
    case 0:
        switch (CardResult(&Mc2Data)) {
        case -2:
            card = &Mc2Data;
            card->message2 = 4;
            MusouMCardKPuts();
            return CardResult(card);
        case -3:
            card = &Mc2Data;
            card->message2 = 7;
            MusouMCardKPuts();
            return CardResult(card);
        case -4:
            Mc2Data.state = 24;
            return 0;
        default:
            if (PlainResult() >= 0) {
                card = &Mc2Data;
                Mc2Data.state = 24;
                return CardResult(card);
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = 1;
                } else {
                    Mc2Data.message2 = 9;
                }
                MusouMCardKPuts();
                return PlainResult();
            }
            break;
        }
        return CardResult(card);
    }
    return 0;
}
