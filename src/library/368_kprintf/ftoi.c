#include "368_kprintf.h"

/* the double's bits arrive as one 64-bit integer (EE soft double) */
int ftoi(unsigned long d)
{
    long exp;

    exp = (long)((d << 1) >> 53) - 1075;
    if (exp < -53)
        return 0;
    if (exp >= 13)
        return 9999;
    d = ((d << 12) >> 12) | (1UL << 52);
    if (exp < 0) {
        exp = -exp;
        d >>= exp - 2;
        if ((d & 3) == 3)
            d = (d >> 2) + 1;
        else
            d >>= 2;
    } else
        d <<= exp;
    return d;
}
