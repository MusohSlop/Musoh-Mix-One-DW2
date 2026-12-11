#include "288_mpeg.h"

void sceMpegInit(void)
{
    *(volatile u_int *)0x1000b020 = 0;
    *(volatile u_int *)0x1000b000 &= ~0x100;
    *(volatile u_int *)0x1000b420 = 0;
    *(volatile u_int *)0x1000b400 &= ~0x100;
    sceIpuInit();
}
