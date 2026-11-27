#include "050_memcard.h"
#include "region.h"
/* EU (SLES_500.57): the default message window sits 20 lines lower. */
#if DW2_REGION >= DW2_REGION_EU
#define MC2_WIN_Y_EU 84
#elif DW2_REGION >= DW2_REGION_US
#define MC2_WIN_Y_EU 64
#else
#define MC2_WIN_Y_EU 64
#endif

void Mc2InitData(void)
{
    int i;
    Mc2Data.state = 0;
    Mc2Data.pending = 0;
    Mc2Data.retries = 0;
    Mc2Data.command = 0;
    Mc2Data.result = -10;
    Mc2Data.port = 0;
    Mc2Data.slot = 0;
    Mc2Data.type = 0;
    Mc2Data.free = 0;
    Mc2Data.formatted = 0;
    Mc2Data.handle = -1;
    Mc2Data.add_directory = 0;
    for (i = 0; i < MC2_FILES; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
    Mc2Data.work = 0;
    Mc2Data.msg_prev = 26;
    Mc2Data.message = 0;
    Mc2Data.msg_text = MC2_TEXT_NONE;
    Mc2Data.msg_prev2 = 26;
    Mc2Data.message2 = 26;
    Mc2Data.msg_text2 = MC2_TEXT_NONE;
    Mc2Data.language = 0;
    Mc2Data.moji_size = 16;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.moji_pitch = MC2_MOJI_PITCH;
#endif
    Mc2Data.win_x = MC2_WIN_X;
    Mc2Data.win_y = MC2_WIN_Y_EU;
    Mc2Data.win_w = MC2_WIN_W;
    Mc2Data.win_h = 64;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = 236;
#if DW2_REGION >= DW2_REGION_US
    Mc2Data.us_extra[0] = 0;
    Mc2Data.us_extra[1] = 0;
#endif
}
