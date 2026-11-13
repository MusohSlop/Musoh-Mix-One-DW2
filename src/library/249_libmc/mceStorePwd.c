#include "249_libmc.h"

void mceStorePwd(void *param)
{
    char *dir = param;
    int len;

    if (dir) {
        len = strlen(MC_UNCACHED(currentDir)) < 1024 ? strlen(MC_UNCACHED(currentDir)) : 1023;
        memcpy(dir, MC_UNCACHED(currentDir), len);
        dir[len] = 0;
    }
}
