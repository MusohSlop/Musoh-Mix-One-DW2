#include "047_option.h"

void OptionOcInit(void)
{
    u32 i;

    ocp = memalign(16, 0x4af80);
    memset(ocp, 0, 0x4af80);
    OC(int, 0x38dc0) = 256;
    OC(int, 0x38dac) = 8;
    OC(int, 0x38db0) = 19;
    OC(int, 0x38d70) = 0;
    OC(int, OC_TICKS) = 0;
    OC(int, 0x38d80) = 0;
    OC(int, 0x38d7c) = 0;
    OC(int, 0x38d78) = 0;
    OC(int, 0x38d84) = 0;
    OC(int, 0x38da8) = 8;
    OC(int, 0x38db4) = 256;
    OC(int, 0x38db8) = 256;
    OC(int, 0x38dbc) = 256;
    for (i = 0; i < 11; i++)
        ((int *)(ocp + 0x38dcc))[i] = 256;
    OC(int, 0x38df8) = 4;
    OC(int, OC_ABORT) = 0;
    OC(int, 0x38dc4) = 0;
    OC(u64, 0x38ee0) = 0;
    OC(u64, 0x38ed8) = 0;
    OC(u64, 0x38ed0) = 0;
    OC(u64, 0x38ec8) = 0;
    for (i = 0; i < 754; i++)
        *(u32 *)(ocp + 0x3945c + i * 96) = i;
}
