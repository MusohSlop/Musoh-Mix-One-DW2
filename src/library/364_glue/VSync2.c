#include "364_glue.h"

long VSync2(void)
{
    volatile int flag;
    volatile long time;
    volatile unsigned int *csr;

    SetVSyncFlag(&flag, &time);
    csr = GS_CSR;
    flag = 0;
    *csr = 4;
    while (!(*csr & 4) && !flag)
        ;
    *csr = 4;
    return time;
}
