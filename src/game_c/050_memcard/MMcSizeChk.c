/* Migrated from legacy slot_C32 (docs/wf/migrate.py) for the US guards. */
#include "region.h"
/* SLUS_200.79: one more card result (6) joins the error cases. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#else
#define CASE_US6
#endif
extern volatile struct { int state;int rest[37]; } Mc2Data;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
extern int Mc2GetDir(int);
extern int MMcSizeChkSub(int);
int MMcSizeChk(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetDir(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: return MMcSizeChkSub(0);
        case 1: break;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcSizeChkSub(1);
        default: return 0;
        }
    }
    return 0;
}
