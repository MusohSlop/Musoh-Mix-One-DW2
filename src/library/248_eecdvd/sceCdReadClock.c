#include "248_eecdvd.h"

typedef struct { unsigned char b[8]; } CdClock8;

int sceCdReadClock(void *rtc)
{
    int ret;

    if (scmd_prechk() == 0)
        return 0;
    if (CD_debug > 0)
        printf("Libcdvd call Clock read 1\n");
    if (sceSifCallRpc(&cdrc, 1, 0, 0, 0, scmdrdata, 16, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 0;
    }
    *(CdClock8 *)rtc = *(CdClock8 *)CD_UNCACHED(&scmdrdata[1]);
    if (CD_debug > 0)
        printf("Libcdvd call Clock read 2\n");
    ret = *(int *)CD_UNCACHED(scmdrdata);
    SignalSema(scmd_semid);
    return ret;
}
