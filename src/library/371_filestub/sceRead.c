#include "371_filestub.h"

int sceRead(int fd, void *buf, int nbyte)
{
    int *sd = _send_data;
    _sceIob *io = get_iob(fd);
    int nowait;

    if (!_fs_init)
        return -1;
    if (io == 0)
        return -9;
    if (io->flags == 0)
        return -9;
    sd[0] = io->fd;
    sd[1] = (int)buf;
    sd[2] = nbyte;
    sd[3] = (int)_intr_data;
    if (io->flags & 0x8000)
        nowait = 1;
    else
        nowait = 0;
    if (!(io->flags & 0x20000000))
        sceSifWriteBackDCache(buf, nbyte);
    sceSifWriteBackDCache(_intr_data, 144);
    sceSifWriteBackDCache(sd, 16);
    if (sceSifCallRpc(&_cd, 2, nowait, sd, 16, _rcv_data, 4, fs_read_intr, _intr_data) < 0)
        return -1;
    if (io->flags & 0x8000)
        return 0;
    return _rcv_data[0];
}
