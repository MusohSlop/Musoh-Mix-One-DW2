#include "291_mpc.h"

u_int _nextBit(int n)
{
    u_int r;

    _waitIpuIdle_inl();
    if (_isTop32dirty || _top32len < n) {
        _sendIpuCommand_inl(0x40000000);
        _top32 = _waitIpuIdle64();
    }
    r = _top32 >> (32 - n);
    _top32len = 32;
    _sendIpuCommand_inl(n | 0x40000000);
    _top32 = _waitIpuIdle64();
    return r;
}
