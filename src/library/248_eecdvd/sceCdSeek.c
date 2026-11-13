#include "248_eecdvd.h"

int sceCdSeek(unsigned int lbn)
{
    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (ncmd_prechk() == 0)
        return 0;
    _lbn_prm[0] = lbn;
    sceSifWriteBackDCache(_lbn_prm, 4);
    sceCdCbfunc_num = 4;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, 5, 1, _lbn_prm, 4, 0, 0, cd_callback, &sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    SignalSema(ncmd_semid);
    return 1;
}
