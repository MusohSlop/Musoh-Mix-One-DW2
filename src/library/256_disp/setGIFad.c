#include "256_disp.h"

QWORD *setGIFad(QWORD *p, int a, long d)
{
    p->a1 = 0;
    p->d0 = (int)(d & 0xffffffff);
    p->a0 = a;
    p->d1 = (int)(d >> 32);
    return p + 1;
}
