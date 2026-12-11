#include "286_libpad.h"

int scePadInit2(int mode)
{
    int i;

    for (i = 0; i < 8; i++) {
        PadData[0][i].open = 0;
        PadData[0][i].slot = 0;
        PadData[0][i].port = 0;
        PadData[1][i].open = 0;
        PadData[1][i].slot = 0;
        PadData[1][i].port = 0;
    }
    buffer[0] = 0x100;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadPortInit: rpc error\n");
        return 0;
    }
    return buffer[3];
}
