#include "249_libmc.h"

int sceMcOpen(int port, int slot, const char *name, int mode)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.port = port;
    sifParamFname.flags = mode;
    sifParamFname.slot = slot;
    sifParamFname.name[1023] = 0;
    ret = sceSifCallRpc(&mcClientID, 2, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 2;
    return ret;
}
