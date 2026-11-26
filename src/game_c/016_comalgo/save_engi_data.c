/* US-only (SLUS_200.79 0x2213b8): the Japanese build has no save_engi_data. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
typedef struct {
    unsigned char pad0[0x3e34];
    unsigned char engi[4];      /* 0x3e34 */
    unsigned char pad1[0x3e88 - 0x3e38];
    unsigned char clear;        /* 0x3e88 */
    unsigned char pad2[7];
    unsigned char player_no;    /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    unsigned char pad3;
    unsigned char army;         /* 0x3e93 */
} MainData;
typedef struct {
    unsigned char pad0[0x15f0];
    unsigned char player_no;    /* 0x15f0 */
    unsigned char army;         /* 0x15f1 */
    unsigned char clear;        /* 0x15f2 */
    unsigned char pad1;
    unsigned char engi[4];      /* 0x15f4 */
    int count0[5];              /* 0x15f8 */
    int count1[5];              /* 0x160c */
    int work[5][20];            /* 0x1620 */
} GameStatus;
extern MainData maindata;
extern GameStatus gstatus;

void save_engi_data(void)
{
    int i;

    gstatus.player_no = maindata.player_no;
    gstatus.army = maindata.army;
    gstatus.clear = maindata.clear;
    if (maindata.stage == 4) gstatus.engi[0] = 0;
    else gstatus.engi[0] = maindata.engi[0];
    if (maindata.stage == 3) gstatus.engi[1] = 0;
    else gstatus.engi[1] = maindata.engi[1];
    if (maindata.stage == 6) gstatus.engi[2] = 0;
    else gstatus.engi[2] = maindata.engi[2];
    gstatus.engi[3] = maindata.engi[3];
    gstatus.count0[maindata.army] = 0;
    gstatus.count1[maindata.army] = 0;
    for (i = 19; i >= 0; i--)
        gstatus.work[maindata.army][i] = 0;
}
#endif
