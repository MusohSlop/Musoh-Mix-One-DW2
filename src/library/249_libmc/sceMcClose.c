#include "249_libmc.h"

int sceMcClose(int fd)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.fd = fd;
    ret = sceSifCallRpc(&mcClientID, 3, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 3;
    return ret;
}
