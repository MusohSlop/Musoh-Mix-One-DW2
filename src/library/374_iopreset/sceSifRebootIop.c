#include "374_iopreset.h"

#define IOP_LOADER_PREFIX "rom0:UDNL "

int sceSifRebootIop(const char *img)
{
    char param[80];
    const char *s = IOP_LOADER_PREFIX;
    char *p;

    p = (char *)img;
    while (*p)
        p++;
    if ((unsigned int)p + sizeof(IOP_LOADER_PREFIX) - (unsigned int)img > sizeof(param)) {
        printf("too long parameter '%s'\n", img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    p = param;
    while (*s)
        *p++ = *s++;
    while (*img)
        *p++ = *img++;
    *p = 0;
    return sceSifResetIop(param, 0);
}
