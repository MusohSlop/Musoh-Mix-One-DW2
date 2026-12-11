#include "371_filestub.h"

int sceFsInit(void)
{
    _sceIob *io;
    int i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&_cd, 0x80000001, 0) < 0)
            return -1;
        if (_cd.serve != 0)
            break;
        i = 0x100000;
        while (i--)
            ;
    }
    for (io = _iob; io < _iob + 16; io++)
        io->flags = 0;
    sceSifWriteBackDCache(_intr_data, 64);
    _fs_init = 1;
    return 0;
}
