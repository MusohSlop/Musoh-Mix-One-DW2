#include "050_memcard.h"

int MMcMkDirSub(int step)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (step) {
    case 0:
        switch (CardResult(card)) {
        case -2:
            card->message2 = 4;
            MusouMCardKPuts();
            return CardResult(card);
        case -3:
            card->message2 = 7;
            MusouMCardKPuts();
            return CardResult(card);
        case -4:
            Mc2Data.state = 24;
            return 0;
        default:
            if (CardResult(card) >= 0) {
                Mc2Data.state = 24;
                return CardResult(card);
            } else {
                if (CardResult(card) < -10) {
                    card->message2 = 1;
                } else {
                    card->message2 = 9;
                }
                MusouMCardKPuts();
                return CardResult(card);
            }
            break;
        }
        return CardResult(card);
    }
    return 0;
}
