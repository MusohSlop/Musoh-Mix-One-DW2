#include "369_sifcmd.h"
#include "ee_macros.h"

int _sceSifCmdIntrHdlr(int ca)
{
    sceSifQword pkt[8];
    sceSifQword *src;
    sceSifCmdHdr *hdr;
    sceSifCmdData *cd;
    CmdDataTable *table;
    int size, n, i, id;

    EE_EI();
    table = &_data_table;
    hdr = (sceSifCmdHdr *)table->pbuf;
    size = hdr->psize;
    if (size == 0)
        return 0;
    n = (size + 15) / 16;
    hdr->psize = 0;
    src = (sceSifQword *)hdr;
    for (i = 0; i < n; i++)
        pkt[i] = src[i];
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
