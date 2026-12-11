#include "256_disp.h"

QWORD *setXYOFFSET_1(QWORD *p, unsigned int x, unsigned int y)
{
    return setGIFad(p, 0x18, (unsigned long)x | (unsigned long)y << 32);
}
