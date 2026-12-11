#include "374_iopreset.h"

int sceSifSyncIop(void)
{
    if (sceSifGetReg(4) & 0x40000) {
        sceSifSetReg(4, 0x40000);
        sceTtyInit();
        return 1;
    }
    return 0;
}
