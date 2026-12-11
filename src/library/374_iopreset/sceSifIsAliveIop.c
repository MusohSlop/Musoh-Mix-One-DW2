#include "374_iopreset.h"

int sceSifIsAliveIop(void)
{
    if (sceSifGetReg(4) & 0x10000)
        return 1;
    return 0;
}
