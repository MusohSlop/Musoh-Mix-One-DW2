#include "248_eecdvd.h"

int sceCdStatus(void)
{
    int ret;

    if (scmd_prechk() == 0)
        return -1;
    if (sceSifCallRpc(&cdrc, 12, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    if (CD_debug > 1)
        printf("status called\n");
    return ret;
}
