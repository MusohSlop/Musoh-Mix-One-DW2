#include "248_eecdvd.h"

int sceCdStop(void)
{
    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (ncmd_prechk() == 0)
        return 0;
    sceCdCbfunc_num = 6;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, 7, 1, 0, 0, 0, 0, cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}
