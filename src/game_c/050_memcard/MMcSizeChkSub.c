#include "050_memcard.h"

enum {
    SIZE_CHECK_QUIET,
    SIZE_CHECK_SHOW_ERROR
};

enum {
    CARD_UNFORMATTED = -2,
    SAVE_ENTRY_MISSING = -4,
    SIZE_CHECK_ERROR = -11,
    SAVE_CLUSTERS_REQUIRED = MC2_SAVE_CLUSTERS,
    STATE_AFTER_SIZE_CHECK = 21
};

enum {
    MSG_NO_PS2_CARD = 1,
    MSG_UNFORMATTED_CARD = 4,
    MSG_NO_SAVE_DATA = 6,
    MSG_INSUFFICIENT_SPACE = 7,
    MSG_SAVE_FAILED = 9
};

static __inline__ int ShowSizeMessage(int message)
{
    MC2DATA *card = &Mc2Data;
    card->message2 = message;
    MusouMCardKPuts();
    return CardResult(card);
}

static __inline__ int AdvanceSizeCheck(void)
{
    MC2DATA *card = &Mc2Data;
    card->state = STATE_AFTER_SIZE_CHECK;
    return CardResult(card);
}

/* CardResult for the two top-level checks: the extra card reads below lift card above the
   Mc2Data high part in global-alloc priority, so card takes s1 and the missing-save arms
   recompute their own pointer into it. */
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

int MMcSizeChkSub(int show_errors)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    MC2DATA *card = &Mc2Data;
    switch (show_errors) {
    case SIZE_CHECK_QUIET:
        switch (SplitCardResult(card)) {
        case CARD_UNFORMATTED:
            return PlainResult();
        case SAVE_ENTRY_MISSING: {
            MC2DATA *c = &Mc2Data;
            if (c->add_directory == 1) {
                return CardResult(c);
            } else {
                if (c->free >= SAVE_CLUSTERS_REQUIRED) {
                    Mc2Data.state = STATE_AFTER_SIZE_CHECK;
                    return 0;
                }
                return SIZE_CHECK_ERROR;
            }
        }
        default:
            if (PlainResult() >= 0) {
                if (CalcMcSize() >= SAVE_CLUSTERS_REQUIRED) {
                    return AdvanceSizeCheck();
                }
                return SIZE_CHECK_ERROR;
            }
            return PlainResult();
        }
    case SIZE_CHECK_SHOW_ERROR:
        switch (SplitCardResult(card)) {
        case CARD_UNFORMATTED:
            return ShowSizeMessage(MSG_UNFORMATTED_CARD);
        case SAVE_ENTRY_MISSING: {
            MC2DATA *c = &Mc2Data;
            if (c->add_directory == 1) {
                c->message2 = MSG_NO_SAVE_DATA;
                MusouMCardKPuts();
                return CardResult(c);
            } else {
                if (c->free >= SAVE_CLUSTERS_REQUIRED) {
                    Mc2Data.state = STATE_AFTER_SIZE_CHECK;
                    return 0;
                }
                c->message2 = MSG_INSUFFICIENT_SPACE;
                MusouMCardKPuts();
                return SIZE_CHECK_ERROR;
            }
        }
        default:
            if (PlainResult() >= 0) {
                if (CalcMcSize() >= SAVE_CLUSTERS_REQUIRED) {
                    return AdvanceSizeCheck();
                }
                Mc2Data.message2 = MSG_INSUFFICIENT_SPACE;
                MusouMCardKPuts();
                return SIZE_CHECK_ERROR;
            } else {
                if (PlainResult() <= SIZE_CHECK_ERROR) {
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
