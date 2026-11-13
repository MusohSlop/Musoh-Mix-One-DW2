#include "249_libmc.h"

sceSifClientData *_lmcGetClientPtr(int **rv, int **cmd)
{
    *rv = retval;
    *cmd = &mcRunCmdNo;
    return &mcClientID;
}
