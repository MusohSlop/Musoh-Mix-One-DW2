#include "256_disp.h"

QWORD *setFRAME_1(QWORD *p, unsigned int fbp, unsigned int fbw, unsigned int psm, unsigned int fbmsk)
{
    return setGIFad(p, 0x4c, (unsigned long)fbp | (unsigned long)fbw << 16 | (unsigned long)psm << 24 | (unsigned long)fbmsk << 32);
}
