/* Migrated from legacy slot_C34 (docs/wf/migrate.py) for the US guards: language 0x80, x/y 0x9c/0xa0. */
#include "region.h"
/* SLUS_200.79: one more card result (6) joins the error cases. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#else
#define CASE_US6
#endif
extern volatile struct {  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
    int state;
#if DW2_REGION >= DW2_REGION_US
    unsigned char gap04[0x68];
    int message;
    unsigned char gap70[0x10];
    int language;
    unsigned char gap84[0x18];  /* US: moji_pitch added */
#else
    unsigned char gap04[0x60];
    int message;
    unsigned char gap68[0x10];
    int language;
    unsigned char gap7c[0x14];
#endif
    int x,y;
} Mc2Data;
extern struct { const char *text[26]; } mcmsg[2];
extern int Mc2GetInfo(int);
extern void InpYnReset(void);
extern int InpYN2Wait(const char*,int,int,int);
extern int MMcCardChkSub(int,int);
int MMcFormatInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[14],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcCardChkSub(3,result);
        default: return 0;
        }
    }
    return 0;
}

int MMcCreateInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[15],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcCardChkSub(4,result);
        default: return 0;
        }
    }
    return 0;
}

int MMcSaveInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[16],Mc2Data.x,Mc2Data.y,2);
            return 0;
        default: return 0;
        }
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcCardChkSub(5,result);
        default: return 0;
        }
    }
    return 0;
}
