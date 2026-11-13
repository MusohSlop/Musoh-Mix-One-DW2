#include "249_libmc.h"

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.param = &sifParamNext;
    if (type)
        sifParamOrd.origin = 1;
    else
        sifParamOrd.origin = 0;
    if (free)
        sifParamOrd.offset = 1;
    else
        sifParamOrd.offset = 0;
    if (format)
        sifParamOrd.size = 1;
    else
        sifParamOrd.size = 0;
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    ret = sceSifCallRpc(&mcClientID, 1, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceGetInfoApdx, &sifParamNext);
    if (ret == 0)
        mcRunCmdNo = 1;
    return ret;
}
