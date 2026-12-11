#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _initRefImages(_RefImage *f0, _RefImage *f1, _RefImage *f2, _RefImage *t0, _RefImage *t1,
                    _RefImage *t2, _RefImage *b0, _RefImage *b1, _RefImage *b2,
                    u_char *buf0, u_char *buf1, u_char *buf2)
{
    int q;
    /* FAKEMATCH: n0..n2 are 0 or 1, so (nK & 2) is always 0. Only combine folds that (nonzero
       bits), after cse1, gcse and cse2 have seen three different products (q + (nK & 2)) * 384,
       so each b line keeps its own mult. combine then folds each one into a mul_acc that is split
       back into mult + addu with the product first, as in the original. */
    int n0, n1, n2;

    f0->buf = (u_long128 *)UNCACHED(buf0);
    f1->buf = (u_long128 *)UNCACHED(buf1);
    f2->buf = (u_long128 *)UNCACHED(buf2);
    t0->buf = (u_long128 *)UNCACHED(buf0);
    t1->buf = (u_long128 *)UNCACHED(buf1);
    t2->buf = (u_long128 *)UNCACHED(buf2);
    /* q is computed after the cached-buffer lines, so the split mask load comes before the
       division's -1 constant in insn order. sched1 then issues the -1 one slot later, its quantity
       outranks UNCACHED(buf0) in local-alloc, and the s0/s1/s2 assignment matches. */
    q = _picWidth * _picHeight / 512;
    n0 = q != 0, n1 = q != 1, n2 = q != 2;
    b0->buf = (u_long128 *)UNCACHED(buf0 + (q + (n0 & 2)) * 384);
    b1->buf = (u_long128 *)UNCACHED(buf1 + (q + (n1 & 2)) * 384);
    b2->buf = (u_long128 *)UNCACHED(buf2 + (q + (n2 & 2)) * 384);
}
