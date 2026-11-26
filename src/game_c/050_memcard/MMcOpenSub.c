#include "050_memcard.h"

static __inline__ int ShowMessage(int message)
{
    MC2DATA *card = &Mc2Data;
    /* FAKEMATCH: single-pass do/while doubles the card pointer's allocation weight so it takes s0 before the shared Mc2Data high part */
    do {
        card->message2 = message;
    } while (0);
    MusouMCardKPuts();
    return CardResult(card);
}

static inline void OpenMessage(int step,int *message){
    *message = 9;
    if (step >= 0) {
        if (step < MC2_OPEN_LOAD_STEPS) {
            *message = 10;
        }
    }
}
int MMcOpenSub(int step)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    int message;
    /* FAKEMATCH: unused buffer reserves the original 16-byte local frame area (80-byte frame) */
    int reserved[4];
    OpenMessage(step,&message);
    switch (step) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
#if DW2_REGION >= DW2_REGION_US
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
#endif
        switch (PlainResult()) {
        case -2:
            return ShowMessage(4);
        case -3:
        case -4:
        case -5:
        case -7:
            return ShowMessage(message);
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state++;
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = 1;
                } else {
                    Mc2Data.message2 = message;
                }
                MusouMCardKPuts();
            }
            return PlainResult();
        }
    }
    return 0;
}
