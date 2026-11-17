#include "050_memcard.h"

enum {
    SIZE_CHECK_QUIET,
    SIZE_CHECK_SHOW_ERROR
};

enum {
    CARD_UNFORMATTED = -2,
    SAVE_ENTRY_MISSING = -4,
    SIZE_CHECK_ERROR = -11,
    SAVE_CLUSTERS_REQUIRED = 128,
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

int MMcSizeChkSub(int show_errors)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    MC2DATA *card = &Mc2Data;
    switch (show_errors) {
    case SIZE_CHECK_QUIET:
        switch (CardResult(card)) {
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
        switch (CardResult(card)) {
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
