#include "249_libmc.h"

int sceMcRename(int port, int slot, const char *oldName, const char *newName)
{
    int ret;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = 16;
    strncpy(sifParamFname.name, oldName, 1023);
    sifParamFname.name[1023] = 0;
    strncpy(buffFileInfo.EntryName, newName, 32);
    buffFileInfo.EntryName[31] = 0;
    sifParamFname.table = &buffFileInfo;
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 19;
    return ret;
}
