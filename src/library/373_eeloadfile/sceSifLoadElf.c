#include "373_eeloadfile.h"

int sceSifLoadElf(const char *name, sceExecData *data)
{
    return _sceSifLoadElfPart(name, "all", data, 1);
}
