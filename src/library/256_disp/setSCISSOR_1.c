#include "256_disp.h"

QWORD *setSCISSOR_1(QWORD *p, unsigned int x0, unsigned int x1, unsigned int y0, unsigned int y1)
{
    return setGIFad(p, 0x40, (unsigned long)x0 | (unsigned long)x1 << 16 | (unsigned long)y0 << 32 | (unsigned long)y1 << 48);
}
