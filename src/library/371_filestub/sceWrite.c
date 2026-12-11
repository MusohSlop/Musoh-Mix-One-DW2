#include "371_filestub.h"

int sceWrite(int fd, const void *buf, int nbyte)
{
    int mode = 0;
    int *sd = _send_data;
    _sceIob *io = get_iob(fd);
    int pre;
    int i;

    if (!_fs_init)
        return -1;
    if (io == 0)
        return -9;
    if (io->flags == 0)
        return -9;
    sd[0] = io->fd;
    sd[2] = nbyte;
    sd[1] = (int)buf;
    if (((unsigned int)buf & 15) == 0)
        pre = 0;
    else
        pre = (((unsigned int)buf >> 4) << 4) + 16 - (unsigned int)buf;
    if (nbyte < pre)
        pre = nbyte;
    if (io->flags & 0x8000)
        mode |= 1;
    if (!(io->flags & 0x20000000))
        sceSifWriteBackDCache((void *)buf, nbyte);
    buf = FS_UNCACHED(buf);
    sd[3] = pre;
    for (i = 0; i < pre; i++) {
        unsigned char *d = (unsigned char *)&sd[4];
        d[i] = ((const unsigned char *)buf)[i];
    }
    if (sceSifCallRpc(&_cd, 3, mode, _send_data, 32, _rcv_data, 4, 0, 0) < 0)
        return -1;
    if (io->flags & 0x8000)
        return 0;
    return _rcv_data[0];
}
