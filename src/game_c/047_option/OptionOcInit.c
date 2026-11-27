#include "047_option.h"

void OptionOcInit(void)
{
    u32 i;

    ocp = memalign(16, OC_ALLOC_SIZE);
    memset(ocp, 0, OC_ALLOC_SIZE);
    OC(int, 0x38d70) = 0;
    OC(int, OC_TICKS) = 0;
    OC(int, 0x38d80) = 0;
    OC(int, 0x38d7c) = 0;
    OC(int, 0x38d78) = 0;
    OC(int, 0x38d84) = 0;
    OC(int, 0x38da8) = 8;
    OC(int, 0x38dac) = 8;
    OC(int, 0x38db4) = OC_NO_TEXT;
    OC(int, 0x38db8) = OC_NO_TEXT;
    OC(int, 0x38dbc) = OC_NO_TEXT;
    OC(int, 0x38db0) = 19;
    OC(int, 0x38dc0) = OC_NO_TEXT;
    for (i = 0; i < OC_TEXT_COUNT; i++)
        ((int *)(ocp+OC_OFS(0x38dcc)))[i] = OC_NO_TEXT;
    OC(int, 0x38dc4) = 0;
    OC(u64, (0x38ee0 + OC_GROW)) = 0;
    OC(u64, (0x38ed8 + OC_GROW)) = 0;
    OC(u64, (0x38ed0 + OC_GROW)) = 0;
    OC(u64, (0x38ec8 + OC_GROW)) = 0;
    OC(int, (0x38df8 + OC_GROW)) = 4;
    OC(int, OC_ABORT) = 0;
    for (i = 0; i < OC_PACKETS; i++)
        *(u32 *)(ocp+OC_OFS(0x3945c + OC_GROW) + i * 96) = i;
}
