#include "292_csc.h"

void _doCSC(u_long128 *buf, int mbs)
{
    sceMpegCbData cbdata;
    int qwc = mbs << 6;

    while ((int)*IPU_CTRL < 0)
        ;
    *D3_MADR = (u_int)buf & 0x0fffffff;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
    _sendIpuCommand(mbs | 0x70000000);
    cbdata.type = 4;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
    while ((*D3_CHCR >> 8) & 1)
        ;
    while ((int)*IPU_CTRL < 0)
        ;
}
