#include "248_eecdvd.h"

int sceCdGetDiskType(void)
{
    if (scmd_prechk() == 0)
        return 0;
    if (sceSifCallRpc(&cdrc, 3, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    SignalSema(scmd_semid);
    return *(int *)CD_UNCACHED(scmdrdata);
}
