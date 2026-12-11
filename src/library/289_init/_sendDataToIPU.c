#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

int _sendDataToIPU(u_long128 *p, int size)
{
    u_long *tag = (u_long *)UNCACHED(_bstag);
    int n;
    int id;
    u_int addr;

    while (size > 0) {
        n = (size > 0xfff40) ? 0xfff40 : size;
        size -= n;
        addr = (u_int)p & 0x0fffffff;
        id = size ? 3 : 0;
        *tag = ((u_long)addr << 32) | ((u_long)id << 28) | (u_int)((n + 15) / 16);
        p = (u_long128 *)((u_char *)p + n);
        tag += 2;
    }
    *D4_TADR = (u_int)_bstag & 0x0fffffff;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;
}
