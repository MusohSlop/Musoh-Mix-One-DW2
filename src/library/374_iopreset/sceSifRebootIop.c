#include "374_iopreset.h"

int sceSifRebootIop(const char *p)
{
    char param[80];
    const char *s = "rom0:UDNL ";
    const char *arg = p;
    char *q;

    while (*p)
        p++;
    if ((unsigned int)(p + 11 - arg) > 80) {
        printf("too long parameter '%s'\n", arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    q = param;
    while (*s)
        *q++ = *s++;
    while (*arg)
        *q++ = *arg++;
    *q = 0;
    return sceSifResetIop(param, 0);
}
