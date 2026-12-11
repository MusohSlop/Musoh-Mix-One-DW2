#include "373_eeloadfile.h"

int sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data)
{
    return _sceSifLoadElfPart(name, secname, data, 1);
}
