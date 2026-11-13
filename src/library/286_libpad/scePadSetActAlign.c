#include "286_libpad.h"

int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    int i;

    buffer[0] = 0x80000107;
    buffer[1] = port;
    buffer[2] = slot;
    for (i = 0; i < 6; i++)
        ((unsigned char *)&buffer[3])[i] = data[i];
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetActAlign: rpc error\n");
        return 0;
    }
    if (buffer[5] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[5];
}
