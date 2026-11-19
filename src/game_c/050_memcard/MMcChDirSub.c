#include "050_memcard.h"

enum {
    CHDIR_FOR_LOAD,
    CHDIR_FOR_SAVE,
    CHDIR_FOR_STARTUP
};

enum {
    CARD_UNFORMATTED = -2,
    DIRECTORY_MISSING = -4,
    CARD_UNAVAILABLE = -11
};

enum {
    STATE_CONFIRM_FORMAT = 6,
    STATE_CONFIRM_CREATE = 12,
    STATE_CONFIRM_OVERWRITE = 15,
    STATE_CHECK_SPACE = 18
};

enum {
    MSG_NO_PS2_CARD = 1,
    MSG_UNFORMATTED_CARD = 4,
    MSG_SAVE_FOUND = 5,
    MSG_NO_SAVE_DATA = 6,
    MSG_SAVE_FAILED = 9,
    MSG_LOAD_FAILED = 10
};

static __inline__ int ShowDirectoryMessage(int message)
{
    MC2DATA *card = &Mc2Data;
    card->message2 = message;
    MusouMCardKPuts();
    return CardResult(card);
}

#define RESET_DIRECTORY_CACHE(card, directory_present) { \
    /* FAKEMATCH: volatile cursors keep the cache stores in loop order */ \
    volatile int *file_present = (card)->first; \
    volatile int *file_size = (card)->second; /* FAKEMATCH: see above */ \
    (card)->add_directory = (directory_present); \
    /* files_left is function-scope: one counter pseudo shared by all four reset loops keeps a0 */ \
    for (files_left = sizeof((card)->first) / sizeof((card)->first[0]) - 1; files_left >= 0; files_left--) { \
        *file_present++ = 0; \
        *file_size++ = 0; \
    } \
}

/* CardResult for the top-level checks: the extra card reads lift card in global-alloc priority. */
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

int MMcChDirSub(int action)
{
    MC2DATA *card = &Mc2Data;
    int files_left;
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (action) {
    case CHDIR_FOR_LOAD:
        switch (SplitCardResult(card)) {
        case CARD_UNFORMATTED:
            return ShowDirectoryMessage(MSG_UNFORMATTED_CARD);
        case DIRECTORY_MISSING:
            return ShowDirectoryMessage(MSG_NO_SAVE_DATA);
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state++;
            } else {
                if (PlainResult() <= CARD_UNAVAILABLE) {
                    Mc2Data.message2 = MSG_NO_PS2_CARD;
                } else {
                    Mc2Data.message2 = MSG_LOAD_FAILED;
                }
                MusouMCardKPuts();
            }
            return PlainResult();
        }
    case CHDIR_FOR_SAVE:
        switch (CardResult(card)) {
        case CARD_UNFORMATTED:
            Mc2Data.state = STATE_CONFIRM_FORMAT;
            Mc2Data.message2 = MSG_UNFORMATTED_CARD;
            MusouMCardKPuts();
            return 0;
        case DIRECTORY_MISSING: {
            MC2DATA *save_card = &Mc2Data;

            Mc2Data.state = STATE_CONFIRM_CREATE;
            save_card->message2 = MSG_NO_SAVE_DATA;
            MusouMCardKPuts();
            RESET_DIRECTORY_CACHE(save_card, 0)
            return 0;
        }
        default:
            if (PlainResult() >= 0) {
                MC2DATA *save_card = &Mc2Data;

                Mc2Data.state = STATE_CONFIRM_OVERWRITE;
                save_card->message = MSG_SAVE_FOUND;
                MusouMCardKPuts();
                RESET_DIRECTORY_CACHE(save_card, 1)
            } else {
                if (PlainResult() <= CARD_UNAVAILABLE) {
                    Mc2Data.message2 = MSG_NO_PS2_CARD;
                } else {
                    Mc2Data.message2 = MSG_SAVE_FAILED;
                }
                MusouMCardKPuts();
            }
            return PlainResult();
        }
    case CHDIR_FOR_STARTUP:
        switch (CardResult(card)) {
        case CARD_UNFORMATTED:
            break;
        case DIRECTORY_MISSING:
            Mc2Data.state = STATE_CHECK_SPACE;
            RESET_DIRECTORY_CACHE(&Mc2Data, 0)
            return 0;
        default:
            if (PlainResult() >= 0) {
                Mc2Data.state = STATE_CHECK_SPACE;
                RESET_DIRECTORY_CACHE(&Mc2Data, 1)
            }
            break;
        }
        return PlainResult();
    }
    return 0;
}
