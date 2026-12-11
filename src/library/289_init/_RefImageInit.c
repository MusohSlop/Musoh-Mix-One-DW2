#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

int _RefImageInit(_RefImage *ref, int width, int height)
{
    ref->width = width;
    ref->height = height;
    ref->mbw = width >> 4;
    ref->mbh = height >> 4;
    return 1;
}
