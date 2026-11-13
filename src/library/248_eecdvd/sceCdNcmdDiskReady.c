#include "248_eecdvd.h"

int sceCdNcmdDiskReady(void)
{
    if (ncmd_prechk() == 0)
        return 0;
    if (sceSifCallRpc(&cdrd, 14, 0, 0, 0, ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return *(int *)CD_UNCACHED(ncmdrdata);
}
