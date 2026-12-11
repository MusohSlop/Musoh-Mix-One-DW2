#include "256_disp.h"

QWORD *setBITBLTBUF(QWORD *p, unsigned int dbp, unsigned int dbw, unsigned int dpsm)
{
    return setGIFad(p, 0x50, (unsigned long)dpsm << 56 | (unsigned long)dbw << 48 | (unsigned long)dbp << 32);
}
