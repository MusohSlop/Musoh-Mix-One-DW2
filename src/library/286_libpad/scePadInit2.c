#include "286_libpad.h"

int scePadInit2(int mode)
{
    int i;
    struct PadInfo *p = &PadData[0][0];

    for (i = 7; i >= 0; i--) {
        p[0].open = 0;
        p[0].slot = 0;
        p[0].port = 0;
        p[8].open = 0;
        p[8].slot = 0;
        p[8].port = 0;
        p++;
    }
    buffer[0] = 0x100;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadPortInit: rpc error\n");
        return 0;
    }
    return buffer[3];
}
