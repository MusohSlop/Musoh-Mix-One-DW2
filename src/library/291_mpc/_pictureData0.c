#include "291_mpc.h"

int _pictureData0(int frame)
{
    int nmb = _widthMB * _heightMB;
    int ret;

    _mbcont.cur = 0;
    _mbcont.last = 0;
    if (_picture_structure != 3)
        nmb >>= 1;
    while ((ret = _slice0(frame, nmb)) == 1 || ret == 3)
        ;
    _waitIpuIdle();
    if (!_waitBdecOut())
        ret = 2;
    while ((*D8_CHCR >> 8) & 1)
        ;
    if (ret == 0)
        _doMC(_mbcont.cur == 0);
    if (ret == 1 || ret == 2)
        _Error("= Skip to the next picture =");
    return ret == 0;
}
