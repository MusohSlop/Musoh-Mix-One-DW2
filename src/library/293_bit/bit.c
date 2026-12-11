#include "293_bit.h"

void _sysbitInit(_sysbit *bp, u_char *start, u_char *top, int size)
{
    bp->size = size;
    bp->start = start;
    bp->bits = 0;
    bp->n = 0;
    bp->total = 0;
    bp->cur = start;
    bp->top = top;
    bp->end = top + size;
    _sysbitFlush(bp, 0);
}

int _sysbitNext(_sysbit *bp, int n)
{
    return bp->bits >> (64 - n);
}

void _sysbitFlush(_sysbit *bp, int n)
{
    bp->bits <<= n;
    bp->n -= n;
    while (bp->n < 57) {
        bp->bits |= (u_long)*bp->cur++ << (56 - bp->n);
        if (bp->cur >= bp->end)
            bp->cur = bp->top;
        bp->n += 8;
    }
    bp->total += n;
}

int _sysbitGet(_sysbit *bp, int n)
{
    int v = _sysbitNext(bp, n);
    _sysbitFlush(bp, n);
    return v;
}

int _sysbitMarker(_sysbit *bp)
{
    int v = _sysbitNext(bp, 1);
    _sysbitFlush(bp, 1);
    return v;
}

void _sysbitJump(_sysbit *bp, int bytes)
{
    bp->bits = 0;
    bp->n = 0;
    bp->total += bytes * 8;
    bp->cur = bp->start + (int)(bp->total >> 3);
    if (bp->cur >= bp->end)
        bp->cur -= bp->size;
    _sysbitFlush(bp, 0);
}

u_char *_sysbitPtr(_sysbit *bp, int bits)
{
    u_char *p = bp->start + (bits >> 3);
    if (p >= bp->end)
        p -= bp->size;
    return p;
}
