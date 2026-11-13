#include "249_libmc.h"

int sceMcSeek(int fd, int offset, int origin)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.origin = origin;
    ret = sceSifCallRpc(&mcClientID, 4, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 4;
    return ret;
}
