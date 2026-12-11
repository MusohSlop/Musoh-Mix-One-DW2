#include "371_filestub.h"

int sceLseek(int fd, int offset, int whence)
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
    sd[1] = offset;
    sd[2] = whence;
    if (io->flags & 0x8000)
        nowait = 1;
    else
        nowait = 0;
    if (sceSifCallRpc(&_cd, 4, nowait, sd, 12, _rcv_data, 4, 0, 0) < 0)
        return -1;
    if (io->flags & 0x8000)
        return 0;
    return _rcv_data[0];
}
