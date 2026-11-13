#include "374_iopreset.h"

int sceSifIsAliveIop(void)
{
    return (sceSifGetReg(4) & 0x10000) != 0;
}
