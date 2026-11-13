#include "249_libmc.h"

int sceMcSync(int mode, int *cmd, int *result)
{
    int ret;
    int i;

    if (mcRunCmdNo == 0)
        return -1;
    ret = sceSifCheckStatRpc(&mcClientID);
    if (mode == 0 && ret) {
        while (sceSifCheckStatRpc(&mcClientID)) {
            i = 100000;
            while (--i)
                ;
        }
        ret = 0;
    }
    ret = !ret;
    if (cmd)
        *cmd = mcRunCmdNo;
    if (ret) {
        mcRunCmdNo = 0;
        if (result)
            *result = retval[0];
    }
    return ret;
}
