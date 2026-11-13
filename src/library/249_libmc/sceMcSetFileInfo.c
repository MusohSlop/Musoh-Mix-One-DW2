#include "249_libmc.h"

int sceMcSetFileInfo(int port, int slot, const char *name, const sceMcTblGetDir *info, unsigned int valid)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    valid &= 7;
    sifParamFname.flags = valid;
    buffFileInfo = *info;
    sifParamFname.table = &buffFileInfo;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 14;
    return ret;
}
