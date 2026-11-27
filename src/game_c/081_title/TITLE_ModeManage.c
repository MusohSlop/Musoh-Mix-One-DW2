#include "081_title.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define TITLE_WORLD_TIME 750
#elif DW2_REGION >= DW2_REGION_US
#define TITLE_WORLD_TIME 900
#else
#define TITLE_WORLD_TIME 900
#endif

enum {
    PAD_UP = 0x10,
    PAD_RIGHT = 0x20,
    PAD_DOWN = 0x40,
    PAD_LEFT = 0x80,
    PAD_DECIDE = TITLE_PAD_DECIDE
};

enum { CRYSTAL_CAMPAIGN, CRYSTAL_FREE_PLAY, CRYSTAL_OPTIONS };
enum { TITLE_NEXT_CONTINUE = 2, TITLE_NEXT_FREE_CONTINUE = 4, TITLE_FINISHED = TITLE_STEP_FINISHED };
enum { MAIN_TITLE = 3, MAIN_CAMPAIGN = 4, MAIN_FREE_PLAY = TITLE_MAIN_FREE_PLAY, MAIN_OPTIONS = TITLE_MAIN_OPTIONS };

int TITLE_ModeManage(int *result)
{
    int next;
    int last_play_mode = TitleCrystalSelect == CRYSTAL_FREE_PLAY;

    TitleCrystalTimer = 0;
    TITLE_CRYSTAL_INOUT(0, 1);
    while (1) {
        if (TitleWorldTimer > TITLE_WORLD_TIME) {
            next = TITLE_FINISHED;
            break;
        }
        if (pad_data) {
            TitleWorldTimer = 0;
            if (pad_tr & PAD_DECIDE) {
                msSeOnMenu(2, 112);
                next = TITLE_FINISHED;
                if (TitleCrystalSelect == CRYSTAL_CAMPAIGN) {
#if DW2_REGION >= DW2_REGION_US
                    if (gstatus.saved || gstatus2.musou_saved)
#else
                    if (gstatus.saved)
#endif
                        next = TITLE_NEXT_CONTINUE;
                    else
                        *result = MAIN_CAMPAIGN;
                } else if (TitleCrystalSelect == CRYSTAL_FREE_PLAY) {
#if DW2_REGION >= DW2_REGION_US
                    if (gstatus2.free_saved)
                        next = TITLE_NEXT_FREE_CONTINUE;
                    else
#endif
                        *result = MAIN_FREE_PLAY;
                } else {
                    *result = MAIN_OPTIONS;
                }
                break;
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
        ++TitleWorldTimer;
    }
#if DW2_REGION >= DW2_REGION_US
    if (next == TITLE_NEXT_CONTINUE || next == TITLE_NEXT_FREE_CONTINUE) {
#else
    if (next == TITLE_NEXT_CONTINUE) {
#endif
        TITLE_CRYSTAL_INOUT(0, 0);
    } else if (*result != MAIN_TITLE) {
        TITLE_CrystalDecide(0);
    }
    return next;
}
