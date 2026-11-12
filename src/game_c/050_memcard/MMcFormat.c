#include "050_memcard.h"

static inline int Result(MC2DATA *card)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    case 0:
    case 2:
        result = card->result;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

static inline int PlainResult(void)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    case 0:
    case 2:
        result = Mc2Data.result;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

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
            if (Result(card) >= 0) {
                Mc2Data.state = 3;
            } else {
                Mc2Data.message = 8;
                MusouMCardKPuts();
            }
            return PlainResult();
        }
        break;
    }
    return 0;
}
