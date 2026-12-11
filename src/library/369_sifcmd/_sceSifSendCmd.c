#include "369_sifcmd.h"

unsigned int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size)
{
    sceSifDmaData dmat[2];
    sceSifCmdHdr *h;
    int count;

    if (pktsize < 16 || pktsize > 112)
        return 0;
    h = (sceSifCmdHdr *)pkt;
    count = 0;
    if (size > 0) {
        count = 1;
        ((sceSifCmdHdr *)pkt)->dsize = size;
        dmat[0].data = (unsigned int)src;
        dmat[0].addr = (unsigned int)dest;
        dmat[0].size = size;
        dmat[0].mode = 0;
        ((sceSifCmdHdr *)pkt)->dest = (unsigned int)dest;
        if (mode & 4)
            sceSifWriteBackDCache(src, size);
    } else {
        ((sceSifCmdHdr *)pkt)->dsize = 0;
        ((sceSifCmdHdr *)pkt)->dest = 0;
    }
    h->psize = pktsize;
    h->cid = cid;
    dmat[count].data = (unsigned int)pkt;
    dmat[count].addr = (unsigned int)_data_table.iopbuf;
    dmat[count].size = pktsize;
    dmat[count].mode = 0x44;
    sceSifWriteBackDCache(pkt, pktsize);
    count++;
    if (mode & 1)
        return isceSifSetDma(dmat, count);
    else
        return sceSifSetDma(dmat, count);
}
