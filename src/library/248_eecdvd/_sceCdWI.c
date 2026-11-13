#include "248_eecdvd.h"

typedef struct { unsigned char b[8]; } CdId8;
extern CdId8 ilinkdt;    /* static in the original file */

int _sceCdWI(const unsigned char *buffer, unsigned int *result)
{
    int ret;

    if (scmd_prechk() == 0)
        return 0;
    ilinkdt = *(const CdId8 *)buffer;
    sceSifWriteBackDCache(&ilinkdt, 8);
    if (sceSifCallRpc(&cdrc, 7, 0, &ilinkdt, 8, scmdrdata, 8, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    *result = *(unsigned int *)CD_UNCACHED(&scmdrdata[1]);
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
