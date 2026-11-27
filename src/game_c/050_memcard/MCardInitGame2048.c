/* US-only (SLUS_200.79 0x290a68): MCardInitGame with Mc2InitWorkBuffer2048's buffer. */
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

#if DW2_REGION >= DW2_REGION_US
void MCardInitGame2048(void)
{
    int i;
    if (Mc2Data.work) {
        free(Mc2Data.work);
        Mc2Data.work = 0;
    }
    Mc2Data.work = memalign(64, 4096);
    Mc2Data.state = 0;
    Mc2Data.add_directory = 0;
    for (i = 0; i < MC2_FILES; i++) {
        Mc2Data.first[i] = 0;
        Mc2Data.second[i] = 0;
    }
    Mc2Data.free_true = 0;
    Mc2Data.language = 0;
    Mc2Data.moji_size = 16;
    Mc2Data.moji_pitch = MC2_MOJI_PITCH;
    Mc2Data.win_x = MC2_WIN_X;
    Mc2Data.win_y = MC2_WIN_Y_EU;
    Mc2Data.win_w = MC2_WIN_W;
    Mc2Data.win_h = 64;
    Mc2Data.inputx = 196;
    Mc2Data.inputy = 236;
}
#endif
