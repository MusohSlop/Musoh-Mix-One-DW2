#include "249_libmc.h"

int sceMcRead(int fd, void *buff, int size)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.fd = fd;
    sifParamOrd.buffer = buff;
    sifParamOrd.size = size;
    sifParamOrd.param = &sifParamNext;
    sceSifWriteBackDCache(buff, size);
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    ret = sceSifCallRpc(&mcClientID, 5, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceIntrReadFixAlign, &sifParamNext);
    if (ret == 0)
        mcRunCmdNo = 5;
    return ret;
}
