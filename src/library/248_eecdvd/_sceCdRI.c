#include "248_eecdvd.h"

typedef struct { unsigned char b[8]; } CdId8;

int _sceCdRI(unsigned char *buffer, unsigned int *result)
{
    int ret;

    if (scmd_prechk() == 0)
        return 0;
    if (sceSifCallRpc(&cdrc, 6, 0, 0, 0, scmdrdata, 16, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    *(CdId8 *)buffer = *(CdId8 *)CD_UNCACHED(&scmdrdata[2]);
    *result = *(unsigned int *)CD_UNCACHED(&scmdrdata[1]);
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
