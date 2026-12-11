#include "286_libpad.h"

int scePadSetActDirect(int port, int slot, const unsigned char *data)
{
    unsigned int *b = buffer;
    unsigned char *d;
    int i;

    b[0] = 0x80000106;
    b[2] = slot;
    b[1] = port;
    d = (unsigned char *)&b[3];
    for (i = 0; i < 6; i++)
        d[i] = data[i];
    if (sceSifCallRpc(&padsif[0], 1, 0, b, 128, b, 128, 0, 0) < 0) {
        kprintf("PadSetActDirect: rpc error\n");
        return 0;
    }
    return b[5];
}
