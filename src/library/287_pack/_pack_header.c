#include "287_pack.h"

int _pack_header(_sysbit *bp, _PackHeader *ph)
{
    u_int hi, mid, lo, stuffing, i;

    _sysbitGet(bp, 34);
    hi = _sysbitGet(bp, 3);
    _sysbitMarker(bp);
    mid = _sysbitGet(bp, 15);
    _sysbitMarker(bp);
    lo = _sysbitGet(bp, 15);
    _sysbitMarker(bp);
    ph->muxRate = _sysbitGet(bp, 9);
    _sysbitGet(bp, 30);
    stuffing = _sysbitGet(bp, 3);
    ph->scr32 = (hi >> 2) & 1;
    ph->scr = (hi << 30) | (mid << 15) | lo;
    for (i = 0; i < stuffing; i++)
        _sysbitGet(bp, 8);
    if (_sysbitNext(bp, 32) == 0x1bb) {
        ph->hasSystemHeader = 1;
        _system_header(bp, ph);
    } else {
        ph->hasSystemHeader = 0;
    }
    return 1;
}
