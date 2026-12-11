#include "364_glue.h"

void VSync(void)
{
    volatile unsigned int *csr = GS_CSR;

    *csr = 4;
    while (!(*csr & 4))
        ;
    *csr = 4;
}
