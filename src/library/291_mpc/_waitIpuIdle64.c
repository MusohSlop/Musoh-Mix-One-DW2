#include "291_mpc.h"

long _waitIpuIdle64(void)
{
    long cmd;
    int i = 0;

    while ((cmd = *IPU_CMD64) < 0 && !(*IPU_CTRL & 0x4000)) {
        if (i++ > 5000) {
            _dispatchMpegCbNodata(_theSceMpeg);
            i = 0;
        }
    }
    return cmd;
}
