#include "248_eecdvd.h"

typedef struct { unsigned char b[16]; } CdModel16;
extern CdModel16 ilinkdt;    /* static in the original file */

int _sceCdWM(const char *buffer, unsigned int *result)
{
    int ret;

    if (scmd_prechk() == 0)
        return 0;
    ilinkdt = *(const CdModel16 *)buffer;
    sceSifWriteBackDCache(&ilinkdt, 16);
    if (sceSifCallRpc(&cdrc, 27, 0, &ilinkdt, 16, scmdrdata, 8, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    *result = *(unsigned int *)CD_UNCACHED(&scmdrdata[1]);
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
