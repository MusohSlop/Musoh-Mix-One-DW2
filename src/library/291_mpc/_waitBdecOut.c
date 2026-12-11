#include "291_mpc.h"

int _waitBdecOut(void)
{
    sceMpegCbDataTimeStamp cbn;
    sceMpegCbDataTimeStamp cb;
    int ret = 1;
    long top;
    u_int bp;
    int n;

    _waitIpuIdle();
    while (*D3_QWC && !(*IPU_CTRL & 0x4000)) {
        if (*D4_QWC == 0 && !(*D4_CHCR & 0x100)) {
            cbn.type = 1;
            _dispatchMpegCallback(_theSceMpeg, (sceMpegCbData *)&cbn);
        }
    }
    bp = *IPU_BP;
    top = *(long *)0x10002030;
    _top32 = top;
    if (top < 0) {
        n = bp & 31;
        _top32len = n ? 32 - n : 0;
    } else {
        _top32len = 32;
    }
    if (*IPU_CTRL & 0x4000) {
        ret = 0;
        _Error("Error code detected(BDEC)");
        cb.type = 2;
        _dispatchMpegCallback(_theSceMpeg, (sceMpegCbData *)&cb);
        *(u_int *)0x10002010 = 0x40000000;
        cb.type = 3;
        _dispatchMpegCallback(_theSceMpeg, (sceMpegCbData *)&cb);
        *D3_CHCR = 0;
        *D3_QWC = 0;
    }
    return ret;
}
