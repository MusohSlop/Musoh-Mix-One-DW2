#include "294_libipu.h"

/* volatile, route B: the original reloads iqval[4] (lq 64(a1)) before each of its four FIFO writes in one basic
   block; the only stores in between go to the constant IPU_in_FIFO address, which GCC does not alias with iqval, so
   a non-volatile table is CSE'd into one load. volatile_test.py iqval: no other unit references it. */
extern volatile u_long128 iqval[5];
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
