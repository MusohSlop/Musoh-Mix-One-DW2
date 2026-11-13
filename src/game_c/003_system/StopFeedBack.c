#include "003_system.h"

void StopFeedBack(void)
{
    int i;
    Config *config = gpDBuffPtr;

    for (i = 0; i < 2; i++) {
        config[i].enabled = 0;
        config[i].alpha = 0;
    }
    *(volatile u64 *)0x120000d0 = 0;
}
