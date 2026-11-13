#include "248_eecdvd.h"

/* "cdread end\n" is the literal first emitted by sceCdRead (merged string in the original .rodata) */
static const char cdread_end[] __attribute__((section(".rodata.cdread_end"))) = "cdread end\n";

int sceCdStream(unsigned int lbn, unsigned int nsectors, void *buf, int cmd, sceCdRMode *mode)
{
    int ret;

    if (ncmd_prechk() == 0)
        return 0;
    if (CD_debug > 0)
        printf("call cdreadstm call\n");
    _rs_data.lbn = lbn;
    _rs_data.nsectors = nsectors;
    _rs_data.buf = buf;
    _rs_data.cmd = cmd;
    if (mode) {
        _rs_data.mode.trycount = mode->trycount;
        _rs_data.mode.spindlctrl = mode->spindlctrl;
        _rs_data.mode.datapattern = mode->datapattern;
    }
    if (CD_debug > 0)
        printf("call cdreadstm cmd\n");
    sceSifWriteBackDCache(&_rs_data, 20);
    if (sceSifCallRpc(&cdrd, 9, 0, &_rs_data, 20, ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(ncmd_semid);
        return 0;
    }
    if (CD_debug > 0)
        printf(cdread_end);
    ret = *(int *)CD_UNCACHED(ncmdrdata);
    SignalSema(ncmd_semid);
    return ret;
}
