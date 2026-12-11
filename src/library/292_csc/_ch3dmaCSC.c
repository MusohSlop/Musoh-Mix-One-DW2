#include "292_csc.h"

int _ch3dmaCSC(int ch)
{
    *D_STAT = 8;
    if (*D3_QWC != 0 || (*D3_CHCR & 0x100)) {
        isCSCerror = 1;
        return 0;
    }
    if (_cscDma.count == 0) {
        *D3_MADR = _cscDma.madr;
        *D3_QWC = _cscDma.qwc;
        *D3_CHCR = 0x100;
        *IPU_CMD = _cscDma.mbs | 0x70000000;
    }
    _cscDma.count++;
    return 0;
}
