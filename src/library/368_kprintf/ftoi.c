#include "368_kprintf.h"

/* Profile note: as 2.10-ee-001003-1 (it splits the return sign-extension and fills the jr delay
   slot with the dsra32, as in the original). The double's bits arrive as one 64-bit integer (EE soft double) */
int ftoi(unsigned long d)
{
    long exp;

    exp = (d << 1) >> 53;
    exp -= 1075;
    if (exp < -53)
        return 0;
    if (exp >= 13)
        return 9999;
    d = (d << 12) >> 12;
    d |= 1UL << 52;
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
