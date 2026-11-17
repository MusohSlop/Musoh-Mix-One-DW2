#include "081_title.h"

enum {
    PAD_UP = 0x10,
    PAD_RIGHT = 0x20,
    PAD_DOWN = 0x40,
    PAD_LEFT = 0x80,
    PAD_CIRCLE = 0x2000
};

enum { CRYSTAL_CAMPAIGN, CRYSTAL_FREE_PLAY, CRYSTAL_OPTIONS };
enum { TITLE_NEXT_CONTINUE = 2, TITLE_FINISHED = 3 };
enum { MAIN_TITLE = 3, MAIN_CAMPAIGN = 4, MAIN_FREE_PLAY = 6, MAIN_OPTIONS = 7 };

int TITLE_ModeManage(int *result)
{
    int next;
    int last_play_mode = TitleCrystalSelect == CRYSTAL_FREE_PLAY;

    TitleCrystalTimer = 0;
    TITLE_CrystalInOut(0, 1);
    if (TitleWorldTimer < 901)
        goto loop;
    next = TITLE_FINISHED;
    goto done;
continue_game:
    next = TITLE_NEXT_CONTINUE;
    goto done;
open_free_play:
    *result = MAIN_FREE_PLAY;
    goto done;
loop:
    {
        if (pad_data) {
            TitleWorldTimer = 0;
            if (pad_tr & PAD_CIRCLE) {
                msSeOnMenu(2, 112);
                next = TITLE_FINISHED;
                if (TitleCrystalSelect == CRYSTAL_CAMPAIGN) {
                    if (gstatus.saved) {
                        goto continue_game;
                    }
                    *result = MAIN_CAMPAIGN;
                } else if (TitleCrystalSelect != CRYSTAL_FREE_PLAY) {
                    *result = MAIN_OPTIONS;
                } else {
                    goto open_free_play;
                }
                goto done;
            } else if (pad_tr & PAD_LEFT) {
                if (TitleCrystalSelect != CRYSTAL_CAMPAIGN) {
                    msSeOnMenu(0, 112);
                    last_play_mode = CRYSTAL_CAMPAIGN;
                    TitleCrystalSelect = CRYSTAL_CAMPAIGN;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & PAD_RIGHT) {
                if (TitleCrystalSelect != CRYSTAL_FREE_PLAY) {
                    msSeOnMenu(0, 112);
                    last_play_mode = CRYSTAL_FREE_PLAY;
                    TitleCrystalSelect = last_play_mode;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & PAD_DOWN) {
                if (TitleCrystalSelect != CRYSTAL_OPTIONS) {
                    msSeOnMenu(0, 112);
                    TitleCrystalSelect = CRYSTAL_OPTIONS;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & PAD_UP) {
                if (TitleCrystalSelect == CRYSTAL_OPTIONS) {
                    msSeOnMenu(0, 112);
                    TitleCrystalSelect = last_play_mode;
                    TitleCrystalTimer = 0;
                }
            }
        }
        TITLE_VSync();
        if (++TitleWorldTimer < 901)
            goto loop;
    }
    next = TITLE_FINISHED;
done:
    if (next == TITLE_NEXT_CONTINUE) {
        TITLE_CrystalInOut(0, 0);
    } else if (*result != MAIN_TITLE) {
        TITLE_CrystalDecide(0);
    }
    return next;
}
