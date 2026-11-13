#include "248_eecdvd.h"

void _Cdvd_cbLoop(void)
{
    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1)
            ExitThread();
        if (CD_debug > 0)
            printf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", sceCdCbfunc, sceCdCbfunc_number);
        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0)
            sceCdCbfunc(sceCdCbfunc_number);
        c_cb_sem = 0;
    }
}
