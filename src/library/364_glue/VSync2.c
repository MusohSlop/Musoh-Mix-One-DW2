#include "364_glue.h"

long VSync2(void)
{
    volatile int flag;
    volatile long time;

    volatile unsigned int *csr = GS_CSR;

    SetVSyncFlag(&flag, &time);
    flag = 0;
    *csr = 4;
    while (!(*csr & 4) && !flag)
        ;
    *csr = 4;
    return time;
}
