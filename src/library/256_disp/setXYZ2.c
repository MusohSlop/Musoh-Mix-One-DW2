#include "256_disp.h"

QWORD *setXYZ2(QWORD *p, unsigned int x, unsigned int y, unsigned int z)
{
    return setGIFad(p, 0x05, (unsigned long)x | (unsigned long)y << 16 | (unsigned long)z << 32);
}
