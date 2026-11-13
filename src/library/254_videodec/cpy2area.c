#include "254_videodec.h"

int cpy2area(unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1)
        return 0;
    if (s0 >= d0) {
        memcpy(pd0, ps0, d0);
        memcpy(pd1, ps0 + d0, s0 - d0);
        memcpy(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, d0 - s0);
        memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        memcpy(pd0, ps0, s0);
        memcpy(pd0 + s0, ps1, s1);
    }
    return s0 + s1;
}
