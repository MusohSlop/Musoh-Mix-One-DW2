#include "291_mpc.h"


int _ipuVdec(int type)
{
    int i = 0;
    long r;
    long top;
    u_int bp;
    int cmd;

    _waitIpuIdle_inl();
    cmd = (type << 26) | 0x30000000;
    *IPU_CMD = cmd;
    _isTop32dirty = _isDirty[cmd >> 28];
    while ((r = *IPU_CMD64) < 0) {
        if (i++ > 5000) {
            i = 0;
            _dispatchMpegCbNodata(_theSceMpeg);
        }
    }
    bp = *IPU_BP;
    top = *(long *)0x10002030;
    _top32 = top;
    if (top < 0)
        _top32len = -(bp & 31) & 31;
    else
        _top32len = 32;
    _isError = (int)r == 0;
    return (short)r;
}
