/* US-only (SLUS_200.79 0x292818, 0x2929a8): MMcSaveGame1/3 for the second save file. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
extern struct { volatile int state; int rest[42]; } Mc2Data;  /* FAKEMATCH: legacy volatile (MMcSaveGame0's US shape; not the audited Mc2Data fields) */
extern int MMcOpenSub(int);
extern int Mc2Seek(int, int, int);
extern int Mc2ExtGameMakeClose2(int);

int MMcSave2Game1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: case 6: return MMcOpenSub(21);
        default: return 0;
        }
    }
    return 0;
}

int MMcSave2Game3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameMakeClose2(phase);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: case 6: return MMcOpenSub(23);
        default: return 0;
        }
    }
    return 0;
}
#endif
