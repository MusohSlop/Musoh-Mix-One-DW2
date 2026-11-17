#include "081_title.h"

int TITLE_ModeManage(int *result)
{
    int next;
    int last = TitleCrystalSelect == 1;

    TitleCrystalTimer = 0;
    TITLE_CrystalInOut(0, 1);
    if (TitleWorldTimer < 901)
        goto loop;
    next = 3;
    goto done;
continue_game:
    next = 2;
    goto done;
open_options:
    *result = 6;
    goto done;
loop:
    {
        if (pad_data) {
            TitleWorldTimer = 0;
            if (pad_tr & 0x2000) {
                msSeOnMenu(2, 112);
                next = 3;
                if (TitleCrystalSelect == 0) {
                    if (gstatus.saved) {
                        goto continue_game;
                    }
                    *result = 4;
                } else if (TitleCrystalSelect != 1) {
                    *result = 7;
                } else {
                    goto open_options;
                }
                goto done;
            } else if (pad_tr & 0x80) {
                if (TitleCrystalSelect != 0) {
                    msSeOnMenu(0, 112);
                    last = 0;
                    TitleCrystalSelect = 0;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & 0x20) {
                if (TitleCrystalSelect != 1) {
                    msSeOnMenu(0, 112);
                    last = 1;
                    TitleCrystalSelect = last;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & 0x40) {
                if (TitleCrystalSelect != 2) {
                    msSeOnMenu(0, 112);
                    TitleCrystalSelect = 2;
                    TitleCrystalTimer = 0;
                }
            } else if (pad_tr & 0x10) {
                if (TitleCrystalSelect == 2) {
                    msSeOnMenu(0, 112);
                    TitleCrystalSelect = last;
                    TitleCrystalTimer = 0;
                }
            }
        }
        TITLE_VSync();
        if (++TitleWorldTimer < 901)
            goto loop;
    }
    next = 3;
done:
    if (next == 2) {
        TITLE_CrystalInOut(0, 0);
    } else if (*result != 3) {
        TITLE_CrystalDecide(0);
    }
    return next;
}
