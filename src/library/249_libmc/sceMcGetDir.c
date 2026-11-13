#include "249_libmc.h"

int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = mode;
    sifParamFname.maxent = maxent;
    sifParamFname.table = table;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    sceSifWriteBackDCache(table, maxent * sizeof(sceMcTblGetDir));
    ret = sceSifCallRpc(&mcClientID, 13, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 13;
    return ret;
}
