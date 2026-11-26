/* Migrated from legacy slot_C36 (docs/wf/migrate.py) for the US guards: 35 mmc_func02 steps (JP 27). */
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#define STATE_END 105
#else
#define STATE_END 81
#endif
extern volatile struct { int state;int rest[37]; } Mc2Data;  /* FAKEMATCH: legacy volatile (migrate.py copy, JP shape kept) */
extern int (*mmc_func02[STATE_END/3])(int);
int MemoryCardProcessGame(unsigned int input)
{
    int result;
    if (input<3) return 2;
    result=0;
    if (Mc2Data.state<STATE_END) {
        if (mmc_func02[Mc2Data.state/3]) result=mmc_func02[Mc2Data.state/3](input);
        else Mc2Data.state=(Mc2Data.state/3+1)*3;
    }
    if (result<0) return 2;
    return Mc2Data.state==STATE_END;
}
