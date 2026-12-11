#include "291_mpc.h"

void _waitIpuIdle(void)
{
    int i = 0;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (i++ > 5000) {
            _dispatchMpegCbNodata(_theSceMpeg);
            i = 0;
        }
    }
}
