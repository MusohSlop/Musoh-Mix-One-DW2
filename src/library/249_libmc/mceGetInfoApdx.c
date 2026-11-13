#include "249_libmc.h"

void mceGetInfoApdx(void *param)
{
    McParamNext *p = MC_UNCACHED(param);

    if (typeAddr)
        *typeAddr = p->v[0];
    if (freeAddr)
        *freeAddr = p->v[1];
    if (formAddr)
        *formAddr = p->v[36];
}
