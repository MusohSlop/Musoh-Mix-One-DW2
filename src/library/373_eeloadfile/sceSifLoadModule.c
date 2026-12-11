#include "373_eeloadfile.h"

int sceSifLoadModule(const char *filename, int args_len, const char *args)
{
    return _sceSifLoadModule(filename, args_len, args, 0);
}
