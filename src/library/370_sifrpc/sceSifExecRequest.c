/* Profile note: cc 2.9-ee-990721 (EE_DI unit), as 2.9-ee-991111a (noreorder short-loop padding of
   the bind-retry delay loop; 2.10 rejects it). */
#include "370_sifrpc.h"
#include "ee_macros.h"

void sceSifExecRequest(sceSifServeData *sd)
{
    sceSifDmaData dmat[2];
    RpcRendPkt *rend;
    void *rec;
    int len, n, i;
    unsigned int id;

    len = 0;
    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec)
        len = sd->rsize;
    if (sd->size > 0)
        sceSifWriteBackDCache(sd->buff, sd->size);
    if (len > 0)
        sceSifWriteBackDCache(rec, len);
    EE_DI();
    if (sd->rid & 4)
        rend = _sceRpcGetFPacket2(&_data_table, (sd->rid >> 16) & 0xffff);
    else
        rend = _sceRpcGetFPacket(&_data_table);
    EE_EI();
    rend->cid = 0x8000000a;
    rend->client = (unsigned int)sd->client;
    if (sd->rmode) {
    retry:
        if (!sceSifSendCmd(0x80000008, rend, 64, rec, sd->receive, len))
            goto retry;
        return;
    }
    rend->rpc_id = 0;
    rend->rec_id = 0;
    n = 0;
    if (len > 0) {
        n = 1;
        dmat[0].data = (unsigned int)rec;
        dmat[0].addr = (unsigned int)sd->receive;
        dmat[0].size = len;
        dmat[0].mode = 0;
    }
    dmat[n].data = (unsigned int)rend;
    dmat[n].addr = (unsigned int)sd->paddr;
    dmat[n].size = 64;
    dmat[n].mode = 0;
    n++;
    do {
        id = sceSifSetDma(dmat, n);
        if (id == 0) {
            i = 0x100000;
            while (i--)
                ;
        }
    } while (id == 0);
}
