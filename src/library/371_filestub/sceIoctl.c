#include "371_filestub.h"

int sceIoctl(int fd, int req, void *arg)
{
    _sceIob *io = get_iob(fd);

    if (!_fs_init)
        return -1;
    if (io == 0)
        return -9;
    if (io->flags == 0)
        return -9;
    if (req == 1) {
        if (sceSifCheckStatRpc(&_cd) == 0)
            *(int *)arg = 0;
        else
            *(int *)arg = req;
        return 0;
    }
    if (io->flags & 0x8000)
        return 0;
    return _rcv_data[0];
    /* FAKEMATCH: unreachable RPC call kept only for its outgoing-argument frame area; the
       original's eliminated request path reserved the same 16 bytes (user-approved). */
    sceSifCallRpc(&_cd, 0, 0, 0, 0, 0, 0, 0, 0);
}
