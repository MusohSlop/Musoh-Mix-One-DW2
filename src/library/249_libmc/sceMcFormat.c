#include "249_libmc.h"

int sceMcFormat(int port, int slot)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, 16, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 16;
    return ret;
}
