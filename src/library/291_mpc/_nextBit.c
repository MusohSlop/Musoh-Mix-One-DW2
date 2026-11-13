#include "291_mpc.h"

u_int _nextBit(int n)
{
    u_int r;
    u_int cmd;

    _waitIpuIdle_inl();
    if (_isTop32dirty || _top32len < n) {
        _sendIpuCommand_inl(0x40000000);
        _top32 = _waitIpuIdle64();
    }
    cmd = n | 0x40000000;
    _top32len = 32;
    r = _top32 >> (32 - n);
    _sendIpuCommand_inl(cmd);
    _top32 = _waitIpuIdle64();
    return r;
}
