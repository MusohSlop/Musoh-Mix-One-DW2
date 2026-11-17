#include "248_eecdvd.h"

int sceCdReadIOPm(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode)
{
    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (ncmd_prechk() == 0)
        return 0;
    _rd_data.lbn = lbn;
    _rd_data.sectors = sectors;
    _rd_data.buf = (unsigned int)buf;
    _rd_data.mode.trycount = mode->trycount;
    _rd_data.mode.spindlctrl = mode->spindlctrl;
    _rd_data.mode.datapattern = mode->datapattern;
    _rd_data.intr = (unsigned int)_rd_intr_data;
    _rd_data.pos = (unsigned int)_Read_cur_pos;
    sceSifWriteBackDCache(&_rd_data, 24);
    sceCdCbfunc_num = 1;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, 13, 1, &_rd_data, 24, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        c_cb_sem = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0)
        printf("cdread end\n");
    SignalSema(ncmd_semid);
    return 1;
}
