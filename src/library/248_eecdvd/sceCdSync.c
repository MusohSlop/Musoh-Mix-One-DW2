#include "248_eecdvd.h"

int sceCdSync(int mode)
{
    if (mode == 0) {
        if (CD_debug > 0)
            printf("N cmd wait\n");
        while (c_cb_sem || sceSifCheckStatRpc(&cdrd))
            ;
        return 0;
    }
    if (c_cb_sem || sceSifCheckStatRpc(&cdrd))
        return 1;
    return 0;
}
