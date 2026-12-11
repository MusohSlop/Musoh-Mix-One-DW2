#include "256_disp.h"

QWORD *setRGBAQ(QWORD *p, unsigned int r, unsigned int g, unsigned int b, unsigned int a, unsigned int q)
{
    return setGIFad(p, 0x01, (unsigned long)r | (unsigned long)g << 8 | (unsigned long)b << 16 | (unsigned long)a << 24
                    | (unsigned long)q << 32);
}
