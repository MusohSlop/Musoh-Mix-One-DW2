#include "368_kprintf.h"

int kputchar(int c)
{
    while (*SIO_ISR & 0x8000)
        ;
    *SIO_TXFIFO = c;
    return c;
}
