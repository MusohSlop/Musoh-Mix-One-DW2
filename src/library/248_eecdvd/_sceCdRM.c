#include "248_eecdvd.h"

typedef struct { unsigned char b[16]; } CdModel16;

int _sceCdRM(char *buffer, unsigned int *result)
{
    int ret;

    if (scmd_prechk() == 0)
        return 0;
    if (sceSifCallRpc(&cdrc, 26, 0, 0, 0, scmdrdata, 24, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    *(CdModel16 *)buffer = *(CdModel16 *)CD_UNCACHED(&scmdrdata[2]);
    *result = *(unsigned int *)CD_UNCACHED(&scmdrdata[1]);
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
