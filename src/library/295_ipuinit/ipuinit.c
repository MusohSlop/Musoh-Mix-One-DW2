#include "294_libipu.h"

extern u_long128 iqval[5];
extern u_long128 vqval[2];

void sceIpuInit(void)
{
    *D4_CHCR = 1;
    *IPU_CTRL = 0x40000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CMD = 0;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_in_FIFO = iqval[0];
    *IPU_in_FIFO = iqval[1];
    *IPU_in_FIFO = iqval[2];
    *IPU_in_FIFO = iqval[3];
    *IPU_in_FIFO = iqval[4];
    *IPU_in_FIFO = iqval[4];
    *IPU_in_FIFO = iqval[4];
    *IPU_in_FIFO = iqval[4];
    *IPU_CMD = 0x50000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CMD = 0x58000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_in_FIFO = vqval[0];
    *IPU_in_FIFO = vqval[1];
    *IPU_CMD = 0x60000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CMD = 0x90000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CTRL = 0x40000000;
    while ((int)*IPU_CTRL < 0)
        ;
    *IPU_CMD = 0;
    while ((int)*IPU_CTRL < 0)
        ;
}
