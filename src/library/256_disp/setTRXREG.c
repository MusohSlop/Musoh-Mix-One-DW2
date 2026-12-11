#include "256_disp.h"

QWORD *setTRXREG(QWORD *p, unsigned int w, unsigned int h)
{
    return setGIFad(p, 0x52, (unsigned long)h << 32 | (unsigned long)w);
}
