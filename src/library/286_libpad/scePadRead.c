#include "286_libpad.h"

int scePadRead(int port, int slot, unsigned char *rdata)
{
    struct PadArea *p = PAD_AREA(port, slot);
    int off;
    int *base;
    int *len;

    sceSifWriteBackDCache(p, 256);
    off = (p[0].frame < p[1].frame) << 7;
    base = &p->length;
    len = (int *)((unsigned char *)base + off);
    memcpy(rdata, ((struct PadArea *)(off + (unsigned int)p))->data, *len);
    return *len;
}
