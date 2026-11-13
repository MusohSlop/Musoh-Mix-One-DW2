#include "371_filestub.h"

int sceLseek(int fd, int offset, int whence)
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
    sd[1] = offset;
    sd[2] = whence;
    if (sceSifCallRpc(&_cd, 4, (io->flags >> 15) & 1, sd, 12, _rcv_data, 4, 0, 0) < 0)
        return -1;
    if (io->flags & 0x8000)
        return 0;
    return _rcv_data[0];
}
