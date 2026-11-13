#include "248_eecdvd.h"

void *sceCdCallback(void (*func)(int))
{
    void *old;

    if (sceCdSync(1))
        return 0;
    old = sceCdCbfunc;
    sceCdCbfunc = func;
    return old;
}
