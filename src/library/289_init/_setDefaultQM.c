#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _setDefaultQM(u_int cmd, u_long128 *qm)
{
    sceMpegCbData cbdata;

    cbdata.type = 2;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
    _waitIpuIdle();
    *IPU_CMD = 0;
    _waitIpuIdle();
    *D4_MADR = (u_int)qm & 0x0fffffff;
    *D4_QWC = 4;
    *D4_CHCR = 0x101;
    _sendIpuCommand(cmd);
    _waitIpuIdle();
    cbdata.type = 3;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
}
