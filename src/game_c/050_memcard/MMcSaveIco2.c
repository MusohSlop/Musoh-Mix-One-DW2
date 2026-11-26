#include "region.h"
/* SLUS_200.79: card result 6 also reports the save-side message and takes the 2048-byte
   variant of the make wrapper; MMcOpenSub has four more steps ahead of the save ones. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#define OPEN_SHIFT 4
extern struct { volatile int state; int rest[42]; } Mc2Data;  /* FAKEMATCH: legacy volatile (JP shape kept; not the audited Mc2Data fields) */
extern int Mc2ExtIcoMakeWrite2048(int);
#else
#define CASE_US6
#define OPEN_SHIFT 0
extern struct { volatile int state; int rest[37]; } Mc2Data;  /* FAKEMATCH: legacy volatile (JP shape kept; not the audited Mc2Data fields) */
#endif
extern int MMcOpenSub(int);
extern int Mc2ExtIcoMakeWrite(int);

int MMcSaveIco2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
#if DW2_REGION >= DW2_REGION_US
    switch (result) {
    case 0: case 1: break;
    case 2: case 3: case 4: case 5: Mc2ExtIcoMakeWrite(phase); break;
    case 6: Mc2ExtIcoMakeWrite2048(phase); break;
    }
#else
    Mc2ExtIcoMakeWrite(phase);
#endif
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 10);
        default: return 0;
        }
    }
    return 0;
}
