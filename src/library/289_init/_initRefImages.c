#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _initRefImages(_RefImage *f0, _RefImage *f1, _RefImage *f2, _RefImage *t0, _RefImage *t1,
                    _RefImage *t2, _RefImage *b0, _RefImage *b1, _RefImage *b2,
                    u_char *buf0, u_char *buf1, u_char *buf2)
{
    int q = _picWidth * _picHeight / 512;

    f0->buf = (u_long128 *)UNCACHED(buf0);
    f1->buf = (u_long128 *)UNCACHED(buf1);
    f2->buf = (u_long128 *)UNCACHED(buf2);
    t0->buf = (u_long128 *)UNCACHED(buf0);
    t1->buf = (u_long128 *)UNCACHED(buf1);
    t2->buf = (u_long128 *)UNCACHED(buf2);
    b0->buf = (u_long128 *)UNCACHED(buf0 + q * 384);
    b1->buf = (u_long128 *)UNCACHED(buf1 + q * 384);
    b2->buf = (u_long128 *)UNCACHED(buf2 + q * 384);
}
