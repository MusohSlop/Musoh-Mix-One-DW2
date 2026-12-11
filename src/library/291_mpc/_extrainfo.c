#include "291_mpc.h"

int _extrainfo(void)
{
    while (_nextBit(1))
        _flushBuf(8);
}
