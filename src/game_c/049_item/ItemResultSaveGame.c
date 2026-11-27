/* US-only (SLUS_200.79 0x2880b8): the Japanese build has no ItemResultSaveGame. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
typedef struct { unsigned char pad[28]; unsigned char inactive; } ItemOwner;
typedef struct { unsigned char pad[32]; ItemOwner *owner; } ItemPlayer;
typedef struct { unsigned char bytes[80]; } ItemGroupInfo;

extern int gGameMode, gGameModeSet;
extern ItemGroupInfo group_info[2][255];
extern ItemPlayer gPlayerData;
extern struct { unsigned char pad[0x3e64]; int time; } maindata;
extern int check_dead_for_leader(ItemGroupInfo *group);
extern void coninue_preper(void);

void ItemResultSaveGame(void)
{
    if (gGameMode & 0xf2) return;
    if (check_dead_for_leader(&group_info[0][0])) return;
    if (check_dead_for_leader(&group_info[1][0])) return;
    if (gPlayerData.owner->inactive) return;
#if DW2_REGION >= DW2_REGION_EU
    if (maindata.time > 299998) return;   /* PAL: 100 minutes at 50 Hz */
#else
    if (maindata.time > 359998) return;
#endif
    if (gGameMode & 8) return;
    gGameModeSet |= 1;
    /* The loop statement keeps the jal: this cc1 refuses a sibcall while the loop nest is not empty. */
    do { coninue_preper(); } while (0);
}
#endif
