#include "249_libmc.h"

int sceMcMkdir(int port, int slot, const char *name)
{
    int ret;

    ret = sceMcOpen(port, slot, name, 0x40);
    if (ret == 0)
        mcRunCmdNo = 11;
    return ret;
}
