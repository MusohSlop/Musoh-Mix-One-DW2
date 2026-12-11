#include "256_disp.h"

QWORD *setDMAscTag(QWORD *p, int spr, unsigned int addr, unsigned int irq, unsigned int id, unsigned int pce, unsigned int qwc)
{
    *(unsigned long *)p = (unsigned long)spr << 63 | (unsigned long)(addr & 0xfffffff0) << 32 | (unsigned long)irq << 31
                        | (unsigned long)id << 28 | (unsigned long)pce << 26 | (unsigned long)qwc;
    return p + 1;
}
