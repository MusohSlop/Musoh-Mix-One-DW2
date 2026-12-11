#include "374_iopreset.h"

int sceSifResetIop(const char *arg, int mode)
{
    sceSifDmaData dma;
    unsigned int addr;
    int i;

    sceSifStopDma();
    addr = sceSifGetReg(0x80000000);
    rdata.mode = mode;
    for (i = 0; arg[i]; i++)
        rdata.arg[i] = arg[i];
    rdata.arglen = i;
    rdata.hdr.dest = 0;
    rdata.hdr.cid = 0x80000003;
    rdata.hdr.dsize = 0;
    rdata.hdr.psize = sizeof(rdata);
    dma.data = (unsigned int)&rdata;
    dma.addr = addr;
    dma.size = sizeof(rdata);
    dma.mode = 0x44;
    sceSifWriteBackDCache(&rdata, sizeof(rdata));
    if (sceSifSetDma(&dma, 1)) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
