#include "050_memcard.h"

static __inline__ int Show(int message)
{
    MC2DATA *card = &Mc2Data;
    card->message2 = message;
    MusouMCardKPuts();
    return CardResult(card);
}

static __inline__ void Clear(int present)
{
    int i;
    int *a = Mc2Data.first;
    int *b = Mc2Data.second;
    Mc2Data.add_directory = present;
    for (i = 4; i >= 0; i--) {
        *a++ = 0;
        *b++ = 0;
    }
}

int MMcChDirSub(int step)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (step) {
    case 0:
        switch (CardResult(card)) {
        case -2:
            return Show(4);
        case -4:
            return Show(6);
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state++;
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = 1;
                } else {
                    Mc2Data.message2 = 10;
                }
                MusouMCardKPuts();
            }
            return PlainResult();
        }
    case 1:
        switch (CardResult(card)) {
        case -2:
            Mc2Data.state = 6;
            Mc2Data.message2 = 4;
            MusouMCardKPuts();
            return 0;
        case -4:
            Mc2Data.state = 12;
            Mc2Data.message2 = 6;
            MusouMCardKPuts();
            Clear(0);
            return 0;
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state = 15;
                Mc2Data.message = 5;
                MusouMCardKPuts();
                Clear(1);
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = 1;
                } else {
                    Mc2Data.message2 = 9;
                }
                MusouMCardKPuts();
            }
            return PlainResult();
        }
    case 2:
        switch (CardResult(card)) {
        case -2:
            break;
        case -4:
            Mc2Data.state = 18;
            Clear(0);
            return 0;
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state = 18;
                Clear(1);
            }
            break;
        }
        return PlainResult();
    }
    return 0;
}
