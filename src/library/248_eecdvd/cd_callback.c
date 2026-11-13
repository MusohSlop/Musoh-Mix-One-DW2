#include "248_eecdvd.h"

void cd_callback(void *rdata)
{
    sceCdCbfunc_num = *(int *)rdata;
    sceCdCbfunc_number = sceCdCbfunc_num;
    iSignalSema(ncmd_semid);
    if (cb_thid != 0 && sceCdCbfunc != 0)
        iSignalSema(cb_semid);
    else
        c_cb_sem = 0;
    sceCdCbfunc_num = 0;
}
