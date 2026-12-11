#include "286_libpad.h"

int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    unsigned int *b = buffer;
    unsigned char *d;
    int i;

    b[0] = 0x80000107;
    b[1] = port;
    b[2] = slot;
    d = (unsigned char *)&b[3];
    for (i = 0; i < 6; i++)
        d[i] = data[i];
    if (sceSifCallRpc(&padsif[0], 1, 0, b, 128, b, 128, 0, 0) < 0) {
        kprintf("PadSetActAlign: rpc error\n");
        return 0;
    }
    if (b[5] == 1)
        scePadSetReqState(port, slot, 2);
    return b[5];
}
