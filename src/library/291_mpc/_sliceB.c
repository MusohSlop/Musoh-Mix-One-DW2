#include "291_mpc.h"

int _sliceB(void)
{
    _qscqsc = _nextBit(5);
    if (_nextBit(1)) {
        _intra_slice = _nextBit(1);
        _flushBuf(7);
        _extrainfo();
    } else {
        _intra_slice = 0;
    }
    return 0;
}
