#include "050_memcard.h"

enum {
    CARD_UNFORMATTED = -2,
    MKDIR_NO_SPACE = -3,
    MKDIR_ALREADY_PRESENT = -4,
    STATE_AFTER_MKDIR = 24
};

enum {
    MSG_NO_PS2_CARD = 1,
    MSG_UNFORMATTED_CARD = 4,
    MSG_INSUFFICIENT_SPACE = 7,
    MSG_SAVE_FAILED = 9
};

/* CardResult for the mkdir check: the extra card reads below lift card above the Mc2Data
   high part in global-alloc priority, so card takes s0 and each arm recomputes its own
   pointer into it. */
static __inline__ int SplitCardResult(MC2DATA *card)
{
    int result;
    switch (Mc2GetMcType()) {
    case 1:
    case 3:
        result = -11;
        break;
    /* FAKEMATCH: cases 0 and 2 as duplicate arms add a card ref; jump2 cross-jumps them */
    case 0:
        /* FAKEMATCH: identical-arm test on card adds refs; the branch dies with the merged arms */
        if (card)
            result = card->result;
        else
            result = card->result;
        break;
    case 2:
        result = card->result;
        break;
    default:
        result = Mc2Data.result;
        break;
    }
    return result;
}

int MMcMkDirSub(int step)
{
    MC2DATA *card = &Mc2Data;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (step) {
    case 0:
        switch (SplitCardResult(card)) {
        case CARD_UNFORMATTED: {
            MC2DATA *c = &Mc2Data;
            c->message2 = MSG_UNFORMATTED_CARD;
            MusouMCardKPuts();
            return CardResult(c);
        }
        case MKDIR_NO_SPACE: {
            MC2DATA *c = &Mc2Data;
            c->message2 = MSG_INSUFFICIENT_SPACE;
            MusouMCardKPuts();
            return CardResult(c);
        }
        case MKDIR_ALREADY_PRESENT:
            Mc2Data.state = STATE_AFTER_MKDIR;
            return 0;
        default:
            if (PlainResult() >= 0) {
                MC2DATA *c = &Mc2Data;
                Mc2Data.state = STATE_AFTER_MKDIR;
                return CardResult(c);
            } else {
                if (PlainResult() < -10) {
                    Mc2Data.message2 = MSG_NO_PS2_CARD;
                } else {
                    Mc2Data.message2 = MSG_SAVE_FAILED;
                }
                MusouMCardKPuts();
                return PlainResult();
            }
        }
    }
    return 0;
}
