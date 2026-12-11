#include "256_disp.h"

QWORD *setTRXPOS(QWORD *p, unsigned int dir, unsigned int dsax, unsigned int dsay)
{
    return setGIFad(p, 0x51, (unsigned long)dir << 59 | (unsigned long)dsay << 48 | (unsigned long)dsax << 32);
}
