/* US-only (SLUS_200.79 0x292738): MMcSaveGame0 for the second save file (MMcOpenSub steps 20-23). */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
extern struct { volatile int state; int rest[42]; } Mc2Data;  /* FAKEMATCH: legacy volatile (MMcSaveGame0's US shape; not the audited Mc2Data fields) */
extern int MMcOpenSub(int);
extern int Mc2ExtGameMakeOpen2(int);
extern int Mc2ExtGameMakeOpen2_2048(int);

int MMcSave2Game0(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    switch (result) {
    case 0: case 1: break;
    case 2: case 3: case 4: case 5: Mc2ExtGameMakeOpen2(phase); break;
    case 6: Mc2ExtGameMakeOpen2_2048(phase); break;
    }
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: case 6: return MMcOpenSub(20);
        default: return 0;
        }
    }
    return 0;
}
#endif
