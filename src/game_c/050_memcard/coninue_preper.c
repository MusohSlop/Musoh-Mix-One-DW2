/* US-only (SLUS_200.79 0x291de0, 0x291df0): the Japanese build has no continue flag. */
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
extern int continue_process;

void coninue_preper(void)
{
    continue_process = 1;
}

int now_continue_process(void)
{
    return continue_process;
}
#endif
