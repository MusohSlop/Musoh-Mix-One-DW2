#include "371_filestub.h"

int sceOpen(const char *name, int mode)
{
    FsOpenParam *sd = (FsOpenParam *)_send_data;
    _sceIob *io;
    int i;
    int fd;

    if (!_fs_init)
        sceFsInit();
    io = new_iob();
    if (io == 0)
        return -19;
    for (i = 0; i < 1024; i++) {
        if ((sd->name[i] = name[i]) == 0)
            break;
    }
    if (i == 1024) {
        sd->name[1023] = 0;
        i = 1023;
    }
    sd->mode = mode & 0x0fffffff;
    if (sceSifCallRpc(&_cd, 0, 0, _send_data, i + 5, _rcv_data, 4, 0, 0) < 0)
        return -1;
    fd = *(int *)FS_UNCACHED(_rcv_data);
    if (fd < 0) {
        io->flags = 0;
        return fd;
    }
    io->fd = fd;
    io->flags |= mode;
    return io - _iob;
}
