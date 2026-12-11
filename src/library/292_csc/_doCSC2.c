#include "292_csc.h"

void _doCSC2(u_long128 *buf, int mbs)
{
    sceMpegCbData cbdata;
    int rest = mbs - 1023;
    int qwc = rest << 6;
    int id;

    _cscDma.count = 0;
    _cscDma.madr = (u_int)(buf + rest * 64) & 0x0fffffff;
    _cscDma.qwc = 1023 << 6;
    _cscDma.mbs = 1023;
    isCSCerror = 0;
    while ((int)*IPU_CTRL < 0)
        ;
    id = AddDmacHandler(3, _ch3dmaCSC, 0);
    *D_STAT = 8;
    EnableDmac(3);
    *D3_MADR = (u_int)buf & 0x0fffffff;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
    *IPU_CMD = rest | 0x70000000;
    cbdata.type = 4;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
    while (_cscDma.count < 2)
        ;
    if (isCSCerror)
        _Error("CSC handler error\n");
    while ((int)*IPU_CTRL < 0)
        ;
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}
