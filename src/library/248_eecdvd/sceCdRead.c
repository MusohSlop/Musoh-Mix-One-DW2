#include "248_eecdvd.h"

int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode)
{
    int size;

    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (ncmd_prechk() == 0)
        return 0;
    _rd_data.lbn = lbn;
    _rd_data.sectors = sectors;
    _rd_data.buf = buf;
    _rd_data.mode.trycount = mode->trycount;
    _rd_data.mode.spindlctrl = mode->spindlctrl;
    _rd_data.mode.datapattern = mode->datapattern;
    _rd_data.intr = _rd_intr_data;
    _rd_data.pos = _Read_cur_pos;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors << 11;
        break;
    }
    _Read_cur_pos[0] = 0;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(_rd_intr_data, 144);
    sceSifWriteBackDCache(&_rd_data, 24);
    sceSifWriteBackDCache(_Read_cur_pos, 4);
    if (CD_debug > 0)
        printf("call cdread cmd\n");
    sceCdCbfunc_num = 1;
    c_cb_sem = 1;
    if (sceSifCallRpc(&cdrd, 1, 1, &_rd_data, 24, 0, 0, cd_read_intr, _rd_intr_data) < 0) {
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
