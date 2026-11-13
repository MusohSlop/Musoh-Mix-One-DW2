#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _clearOnce(void)
{
    _ipuSetMPEG1(1);
    _mbcont[0] = _buffbase;
    _mbcont[1] = _buffbase + 6144;
    _mbcont[80] = _buffbase + 6912;
    _mbcont[81] = _buffbase + 13056;
    _mbcont[160] = 0;
}
