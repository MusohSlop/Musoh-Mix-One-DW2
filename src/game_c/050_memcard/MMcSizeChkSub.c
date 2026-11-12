#include "050_memcard.h"

static __inline__ int Message(int message)
{
    MC2DATA *card = &Mc2Data;
    card->message2 = message;
    MusouMCardKPuts();
    return CardResult(card);
}

static __inline__ int SetState(int state)
{
    MC2DATA *card = &Mc2Data;
    card->state = state;
    return CardResult(card);
}

int MMcSizeChkSub(int step)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    MC2DATA *card = &Mc2Data;
    switch (step) {
    case 0:
        switch (CardResult(card)) {
        case -2:
            return PlainResult();
        case -4: {
            MC2DATA *c = &Mc2Data;
            if (c->add_directory == 1) {
                return CardResult(c);
            } else {
                if (c->free >= 128) {
                    Mc2Data.state = 21;
                    return 0;
                }
                return -11;
            }
        }
        default:
            if (PlainResult() >= 0) {
                if (CalcMcSize() >= 128) {
                    return SetState(21);
                }
                return -11;
            }
            return PlainResult();
        }
    case 1:
        switch (CardResult(card)) {
        case -2:
            return Message(4);
        case -4: {
            MC2DATA *c = &Mc2Data;
            if (c->add_directory == 1) {
                c->message2 = 6;
                MusouMCardKPuts();
                return CardResult(c);
            } else {
                if (c->free >= 128) {
                    Mc2Data.state = 21;
                    return 0;
                }
                c->message2 = 7;
                MusouMCardKPuts();
                return -11;
            }
        }
        default:
            if (PlainResult() >= 0) {
                if (CalcMcSize() >= 128) {
                    return SetState(21);
                }
                Mc2Data.message2 = 7;
                MusouMCardKPuts();
                return -11;
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = 1;
                } else {
                    Mc2Data.message2 = 9;
                }
                MusouMCardKPuts();
                return PlainResult();
            }
        }
    }
    return 0;
}
