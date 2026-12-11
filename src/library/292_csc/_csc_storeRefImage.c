#include "292_csc.h"

void _csc_storeRefImage(_RefImage *ref)
{
    sceMpegCbData cbdata;
    _sceMpegSys *sys = _theSceMpeg->sys;
    int mbs = ref->mbw * ref->mbh;

    cbdata.type = 2;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
    if (*IPU_CTRL & 0x4000)
        *IPU_CTRL = 0x40000000;
    while ((int)*IPU_CTRL < 0)
        ;
    _sendIpuCommand(0);
    while ((int)*IPU_CTRL < 0)
        ;
    *D4_MADR = (u_int)ref->buf & 0x0fffffff;
    *D4_QWC = mbs * 24;
    *D4_CHCR = 0x101;
    if (mbs < 1024)
        _doCSC(sys->imageBuff, mbs);
    else
        _doCSC2(sys->imageBuff, mbs);
    cbdata.type = 3;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
}
