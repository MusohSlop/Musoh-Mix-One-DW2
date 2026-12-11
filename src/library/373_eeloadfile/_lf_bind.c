#include "373_eeloadfile.h"

static int _lf_bind(void)
{
    int i;

    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&cd, 0x80000006, 0) < 0)
                return -1;
            if (cd.serve != 0) {
                _bind_check = 0;
                return 0;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    return 0;
}
