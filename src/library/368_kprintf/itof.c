#include "368_kprintf.h"

/* builds the bits of a double from a 64-bit integer; the result is then converted as an
   unsigned 64-bit value (__floatdidf + dpadd), as in the original */
double itof(long x)
{
    long n, v;
    unsigned long sign, exp;

    n = 0;
    sign = 0;
    if (x == 0)
        return 0;
    v = x;
    if (x < 0) {
        v = -x;
        sign = 1UL << 63;
    }
    while (v != 1) {
        v >>= 1;
        n++;
    }
    exp = n + 1023;
    if (n < 53) {
        x <<= 64 - n;
        x >>= 12;
    }
    return sign | (exp << 52) | x;
}
