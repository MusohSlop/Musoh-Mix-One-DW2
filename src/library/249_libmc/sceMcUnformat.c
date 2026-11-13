#include "249_libmc.h"

int sceMcUnformat(int port, int slot)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, 17, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 17;
    return ret;
}
