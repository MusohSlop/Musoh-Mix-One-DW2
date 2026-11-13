#include "249_libmc.h"

int sceMcChdir(int port, int slot, const char *newDir, char *curDir)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.table = currentDir;
    strncpy(sifParamFname.name, newDir, 1023);
    sifParamFname.name[1023] = 0;
    sceSifWriteBackDCache(currentDir, sizeof(currentDir));
    ret = sceSifCallRpc(&mcClientID, 12, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceStorePwd, curDir);
    if (ret == 0)
        mcRunCmdNo = 12;
    return ret;
}
