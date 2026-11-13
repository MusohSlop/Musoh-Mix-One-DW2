#include "248_eecdvd.h"

extern int TrayReq;    /* static in the original file */

int sceCdTrayReq(int mode, unsigned int *traycnt)
{
    int ret;

    if (scmd_prechk() == 0)
        return -1;
    TrayReq = mode;
    sceSifWriteBackDCache(&TrayReq, 4);
    if (sceSifCallRpc(&cdrc, 5, 0, &TrayReq, 4, scmdrdata, 8, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return -1;
    }
    if (traycnt != 0)
        *traycnt = *(unsigned int *)CD_UNCACHED(&scmdrdata[1]);
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
