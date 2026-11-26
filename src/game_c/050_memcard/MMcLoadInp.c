/* Migrated from legacy slot_C35 (docs/wf/migrate.py) for the US guards: message 0x6c, language 0x80,
   x/y 0x9c/0xa0. */
#include "region.h"
/* SLUS_200.79: one more card result (6) joins the error cases. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#else
#define CASE_US6
#endif
extern struct {
    volatile int state;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
#if DW2_REGION >= DW2_REGION_US
    unsigned char gap04[0x68];
    int message;
    unsigned char gap70[0x10];
    volatile int language;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
    unsigned char gap84[0x18];  /* US: moji_pitch added */
#else
    unsigned char gap04[0x60];
    int message;
    unsigned char gap68[0x10];
    volatile int language;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
    unsigned char gap7c[0x14];
#endif
    volatile int x,y;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
} Mc2Data;
extern struct { const char *text[26]; } mcmsg[2];
extern int Mc2GetInfo(int);
extern void InpYnReset(void);
extern int InpYN2Wait(const char*,int,int,int);
extern int MMcCardChkSub(int,int);
extern void MusouMCardKPuts(void);
int MMcLoadInp(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2GetInfo(phase);
    switch (phase) {
    case 0:
        switch (result) {
        case 0: return 0;
        case 1:
            InpYnReset();
            InpYN2Wait(mcmsg[Mc2Data.language].text[17],Mc2Data.x,Mc2Data.y,2);
            Mc2Data.message=12;
            MusouMCardKPuts();
            return 0;
        case 2: case 3: case 4: case 5: CASE_US6 break;
        default: return 0;
        }
        break;
    case 1: break;
    case 2:
        switch (result) {
        case 0: return 0;
        case 1: return MMcCardChkSub(1,result);
        case 2: case 3: case 4: case 5: CASE_US6 break;
        default: return 0;
        }
    }
    return 0;
}
