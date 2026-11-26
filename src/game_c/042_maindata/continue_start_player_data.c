/* US-only (SLUS_200.79 0x2598e8): the Japanese build has no continue_start_player_data. On a continue it reloads the
   player's saved kills, level and b3 for the current map (the first record reads of load_start_player_data). */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
#include "042_maindata.h"

typedef struct SavedStatus {
    unsigned char prefix[0x17b0];
    StageRecord record[28];
} SavedStatus;
#define SAVED_PLAYER_RECORDS (((SavedStatus *)&gstatus)->record)

void continue_start_player_data(void)
{
    maindata.w3ddc = SAVED_PLAYER_RECORDS[maindata.map].kills;
    maindata.w3dd4 = SAVED_PLAYER_RECORDS[maindata.map].level;
    maindata.w3dd8 = SAVED_PLAYER_RECORDS[maindata.map].b3;
}
#endif
