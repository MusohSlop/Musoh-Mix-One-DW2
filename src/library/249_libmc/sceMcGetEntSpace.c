#include "249_libmc.h"

int sceMcGetEntSpace(int port, int slot, const char *path)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, path, 1023);
    sifParamFname.name[1023] = 0;
    ret = sceSifCallRpc(&mcClientID, 18, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 18;
    return ret;
}
