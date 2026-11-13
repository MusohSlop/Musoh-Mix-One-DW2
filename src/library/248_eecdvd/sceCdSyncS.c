#include "248_eecdvd.h"

int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (CD_debug > 0)
            printf("S cmd wait\n");
        while (sceSifCheckStatRpc(&cdrc))
            ;
        return 0;
    }
    return sceSifCheckStatRpc(&cdrc);
}
