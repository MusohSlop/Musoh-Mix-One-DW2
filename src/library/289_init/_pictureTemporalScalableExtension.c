#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _pictureTemporalScalableExtension(void)
{
    _Error("_pictureTemporalScalableExtension is not supported");
}
