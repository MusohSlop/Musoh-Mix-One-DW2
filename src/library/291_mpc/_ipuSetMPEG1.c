#include "291_mpc.h"

void _ipuSetMPEG1(int mpeg1)
{
    *IPU_CTRL = (*IPU_CTRL & ~0x00800000) | (mpeg1 << 23);
}
