#include "371_filestub.h"

int sceClose(int fd)
{
    int *sd = _send_data;
    _sceIob *io = get_iob(fd);

    if (!_fs_init)
        return -1;
    if (io == 0)
        return -9;
    if (io->flags == 0)
        return -9;
    sd[0] = io->fd;
    if (sceSifCallRpc(&_cd, 1, 0, sd, 4, _rcv_data, 4, 0, 0) < 0)
        return -1;
    io->flags = 0;
    return _rcv_data[0];
}
