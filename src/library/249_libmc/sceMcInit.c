#include "249_libmc.h"

int sceMcInit(void)
{
    int i;
    int ret;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
            printf("bind error libmc \n");
            while (1)
                ;
        }
        if (mcClientID.serve != 0)
            break;
        i = 0x100000;
        while (--i)
            ;
    }
    ret = sceSifCallRpc(&mcClientID, 254, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 12, 0, 0);
    if (ret < 0) {
        mcClientID.serve = 0;
        return ret - 100;
    }
    if (retval[1] < 517) {
        printf("libmc: too old release of mcserv.irx\n");
        mcClientID.serve = 0;
        return -120;
    }
    if (retval[2] < 518) {
        printf("libmc: too old release of mcman.irx\n");
        mcClientID.serve = 0;
        return -121;
    }
    return retval[0];
}
