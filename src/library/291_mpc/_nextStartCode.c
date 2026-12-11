#include "291_mpc.h"

void _nextStartCode(void)
{
    int n;

    _waitIpuIdle();
    n = -(*IPU_BP & 7) & 7;
    if (n)
        _flushBuf(n);
    while (_peepBit(24) != 1)
        _flushBuf(8);
}
