#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define TEXT_NONE 128
#else
#define TEXT_NONE 256
#endif
extern volatile struct {
    int state, field04, field08, command, result, field14, field18;
    int type, free, field24;
    volatile int handle;
#if DW2_REGION >= DW2_REGION_US
    int field2c, first[6], second[6], free_true;
#else
    int field2c, first[5], second[5], free_true;
#endif
    void * volatile work;
    int field60, message;
    volatile unsigned int slot;
    int field6c, field70;
    volatile unsigned int slot2;
    int field78, field7c, field80, field84, field88, field8c, field90, field94;
} Mc2Data;
extern void KPutsFade(int,int,int);
extern void KPutsPlAnimeSet(int,int,int);
extern void InpYNClose(void);
extern int sceMcClose(int);
extern int sceMcSync(int,int*,int*);
extern void free(void*);

int Mc2ClearMcMsgNo(void)
{
    if (Mc2Data.slot < TEXT_NONE) {
        KPutsFade(Mc2Data.slot,1,16);
        KPutsPlAnimeSet(Mc2Data.slot,3,16);
        Mc2Data.field60 = 26;
        Mc2Data.message = 0;
        Mc2Data.slot = TEXT_NONE;
    }
    if (Mc2Data.slot2 < TEXT_NONE) {
        KPutsFade(Mc2Data.slot2,1,16);
        KPutsPlAnimeSet(Mc2Data.slot2,3,16);
        Mc2Data.field6c = 26;
        Mc2Data.field70 = 26;
        Mc2Data.slot2 = TEXT_NONE;
    }
    return 0;
}
