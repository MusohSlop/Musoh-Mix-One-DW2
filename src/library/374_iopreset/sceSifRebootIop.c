#include "374_iopreset.h"

static __inline__ int _strlen(const char *s)
{
    const char *p = s;

    while (*p)
        p++;
    return p - s;
}

int sceSifRebootIop(const char *arg)
{
    char param[80];
    const char *s = "rom0:UDNL ";
    char *q;

    if ((unsigned int)(_strlen(arg) + 11) > 80) {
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
