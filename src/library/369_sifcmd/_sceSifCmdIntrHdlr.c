#include "369_sifcmd.h"
#include "ee_macros.h"

/* Draft (nonmatching): hdr is a volatile-qualified header pointer. The original re-reads the
   packet cid in each branch and keeps lbu+andi for psize, which only volatile accesses give;
   the receive buffer is written by SIF DMA (IOP), but the qualifier is not ruled on yet. */

int _sceSifCmdIntrHdlr(int ca)
{
    sceSifQword pkt[7];
    sceSifQword *src, *dst;
    volatile sceSifCmdHdr *hdr;
    sceSifCmdData *cd;
    CmdDataTable *table;
    int size, n, i, id;

    table = &_data_table;
    EE_EI();
    hdr = (sceSifCmdHdr *)table->pbuf;
    size = hdr->psize;
    if (size == 0)
        return 0;
    n = (size + 15) / 16;
    src = (sceSifQword *)hdr;
    hdr->psize = 0;
    dst = pkt;
    for (i = 0; i < n; i++)
        *dst++ = *src++;
    isceSifSetDChain();
    hdr = (sceSifCmdHdr *)pkt;
    if (hdr->cid < 0) {
        id = hdr->cid & 0x7fffffff;
        if (id < table->sys_size) {
            cd = &table->sys_cmd_buffer[id];
            if (cd->func != 0)
                cd->func(pkt, cd->data);
        }
    } else {
        id = hdr->cid;
        if (id < table->size) {
            cd = &table->cmd_buffer[id];
            if (cd->func != 0)
                cd->func(pkt, cd->data);
        }
    }
    return 0;
}
