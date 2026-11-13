#include "253_audiodec.h"

int sendToIOP(int dst, unsigned char *src, int size)
{
    sceSifDmaData transData;
    unsigned int did;

    if (size <= 0)
        return 0;
    transData.data = (unsigned int)src;
    transData.addr = (unsigned int)dst;
    transData.size = size;
    transData.mode = 0;
    FlushCache(0);
    did = sceSifSetDma(&transData, 1);
    while (sceSifDmaStat(did) >= 0)
        ;
    return size;
}
