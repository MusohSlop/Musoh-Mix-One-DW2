#include "291_mpc.h"

void _sendIpuCommand(u_int cmd)
{
    *IPU_CMD = cmd;
    _isTop32dirty = _isDirty[cmd >> 28];
}
