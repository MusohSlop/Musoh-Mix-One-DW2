#include "254_videodec.h"

int kpmVideoDecFlush(VideoDec *vd)
{
    unsigned char seq_end_code[4] = { 0x00, 0x00, 0x01, 0xb7 };
    unsigned char *pd0, *pd1;
    int d0, d1;

    kpmVideoDecBeginPut(vd, &pd0, &d0, &pd1, &d1);
    if (d0 + d1 < 4)
        return 0;
    kpmVideoDecEndPut(vd, cpy2area((unsigned char *)(((unsigned int)pd0 & 0x0fffffff) | 0x20000000), d0,
                                   (unsigned char *)(((unsigned int)pd1 & 0x0fffffff) | 0x20000000), d1,
                                   seq_end_code, 4, 0, 0));
    kpmViBufFlush(&vd->vibuf);
    if (vd->state == 0)
        vd->state = 2;
    return 1;
}
