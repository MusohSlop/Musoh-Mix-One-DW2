#include "248_eecdvd.h"

int sceCdGetError(void)
{
    if (scmd_prechk() == 0)
        return -1;
    if (sceSifCallRpc(&cdrc, 4, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    SignalSema(scmd_semid);
    return *(int *)CD_UNCACHED(scmdrdata);
}
