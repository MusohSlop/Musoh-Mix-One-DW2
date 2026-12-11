#include "291_mpc.h"

void _flushBuf(int n)
{
    _waitIpuIdle_inl();
    _sendIpuCommand_inl(n | 0x40000000);
    _top32 = _waitIpuIdle64();
    _top32len = 32;
}
