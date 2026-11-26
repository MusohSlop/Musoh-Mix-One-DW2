/* Migrated from legacy slot_C33 (docs/wf/migrate.py) for the US guards: message at 0x6c (one more
   save file in first[]/second[]). */
#include "region.h"
/* SLUS_200.79: one more card result (6) joins the error cases. */
#if DW2_REGION >= DW2_REGION_US
#define CASE_US6 case 6:
#else
#define CASE_US6
#endif
extern volatile struct {  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
    int state;
    unsigned char gap04[0x28];
    int field2c;
#if DW2_REGION >= DW2_REGION_US
    unsigned char gap30[0x3c];  /* US: one more first[]/second[] file each */
#else
    unsigned char gap30[0x34];
#endif
    int message;
    unsigned char tail[0x30];
} Mc2Data;
extern const char *dirname;
extern int Mc2Chdir(int,const char*);
extern int MMcChDirSub(int);
extern int Mc2Mkdir(int,const char*);
extern int MMcMkDirSub(int);
extern void MusouMCardKPuts(void);
int MMcChDir(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    Mc2Chdir(phase,dirname);
    switch (phase) {
    case 0: case 1: return 0;
    case 2:
        switch (result) {
        case 0: return MMcChDirSub(2);
        case 1: return MMcChDirSub(0);
        case 2: case 3: case 4: case 5: CASE_US6 return MMcChDirSub(1);
        default: return 0;
        }
    }
    return 0;
}
int MMcMkdir(int result)
{
    int phase=Mc2Data.state-(Mc2Data.state/3)*3;
    if (!phase) {
        Mc2Data.message=19;
        MusouMCardKPuts();
    }
    if (Mc2Data.field2c) {
        Mc2Data.state=24;
        return 0;
    }
    Mc2Mkdir(phase,dirname);
    switch (phase) {
    case 0: return 0;
    case 1: break;
    case 2:
        switch (result) {
        case 0: case 1: return 0;
        case 2: case 3: case 4: case 5: CASE_US6 return MMcMkDirSub(0);
        default: return 0;
        }
    }
    return 0;
}
