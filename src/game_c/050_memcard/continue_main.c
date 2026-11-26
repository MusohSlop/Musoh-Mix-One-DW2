/* US-only (SLUS_200.79 0x291398): MemoryCardProcessGame for the continue save (mmc_func02 with input 6),
   clearing Mc2Data.us_extra[1] at state 0. */
#include "050_memcard.h"

#if DW2_REGION >= DW2_REGION_US
extern int (*mmc_func02[MC2_STATE_END / 3])(int);

int continue_main(void)
{
    int result;
    if (!Mc2Data.state) Mc2Data.us_extra[1] = 0;
    result = 0;
    if (Mc2Data.state < MC2_STATE_END) {
        if (mmc_func02[Mc2Data.state / 3]) result = mmc_func02[Mc2Data.state / 3](6);
        else Mc2Data.state = (Mc2Data.state / 3 + 1) * 3;
    }
    if (result < 0) return 2;
    return Mc2Data.state == MC2_STATE_END;
}
#endif
