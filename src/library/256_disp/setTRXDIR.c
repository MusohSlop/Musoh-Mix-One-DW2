#include "256_disp.h"

QWORD *setTRXDIR(QWORD *p, unsigned int xdir)
{
    return setGIFad(p, 0x53, (unsigned long)xdir);
}
