#define OC_REGION_ONLY
#include "047_option.h"
extern volatile struct { int state;int rest[37]; } Mc2Data;
extern int (*mmc_func01[27])(int);
extern int (*mmc_func02[27])(int);
int MemoryCardProcess(int input)
{
    int result=0;
    if (input==1) {
        if (Mc2Data.state<OC_MC_STATE_END) {
            if (mmc_func01[Mc2Data.state/3]) result=mmc_func01[Mc2Data.state/3](1);
            else Mc2Data.state=(Mc2Data.state/3+1)*3;
        }
    } else {
        if (Mc2Data.state<OC_MC_STATE_END) {
            if (mmc_func02[Mc2Data.state/3]) result=mmc_func02[Mc2Data.state/3](2);
            else Mc2Data.state=(Mc2Data.state/3+1)*3;
        }
    }
    if (result<0) return 2;
    return Mc2Data.state==OC_MC_STATE_END;
}
