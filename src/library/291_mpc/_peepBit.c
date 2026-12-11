#include "291_mpc.h"

u_int _peepBit(int n)
{
    if (_isTop32dirty || _top32len < n) {
        _waitIpuIdle_inl();
        _sendIpuCommand_inl(0x40000000);
        _top32 = _waitIpuIdle64();
        _top32len = 32;
    }
    return _top32 >> (32 - n);
}
