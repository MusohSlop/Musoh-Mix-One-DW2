#include "region.h"
/* SLUS_200.79: one more card result (6) reports the save-side message, and MMcOpenSub has
   four more steps ahead of the save ones. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#define OPEN_SHIFT 4
#else
#define CASE_US6
#define OPEN_SHIFT 0
#endif
#if DW2_REGION >= DW2_REGION_US
extern struct { volatile int state; int rest[42]; } Mc2Data;  /* FAKEMATCH: legacy volatile (JP shape kept; not the audited Mc2Data fields) */
#else
extern struct { volatile int state; int rest[37]; } Mc2Data;  /* FAKEMATCH: legacy volatile (JP shape kept; not the audited Mc2Data fields) */
#endif
extern int Mc2ExtSysMakeOpen(int);
extern int MMcOpenSub(int);
extern int Mc2Seek(int,int,int);
extern int Mc2ExtSysMakeWrite(int);
extern int Mc2Close(int);
extern int Mc2ExtIcoMakeOpen(int);
extern int Mc2ExtIcoMakeWrite(int);
extern int Mc2ExtIcoMakeClose(int);
extern int Mc2ExtGameMakeOpen(int);
extern int Mc2ExtGameMakeWrite(int);
extern int Mc2ExtGameMakeClose(int);
int MMcSaveSys0(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtSysMakeOpen(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 4);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 5);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys2(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtSysMakeWrite(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 6);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveSys3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Close(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 7);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 9);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveIco3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtIcoMakeClose(phase);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 11);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame1(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2Seek(phase, 0, 0);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 13);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveGame3(int result)
{
    int phase = Mc2Data.state - (Mc2Data.state / 3) * 3;
    Mc2ExtGameMakeClose(phase);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcOpenSub(OPEN_SHIFT + 15);
        default: return 0;
        }
    }
    return 0;
}
