#include "369_sifcmd.h"
#include "ee_macros.h"

int _sceSifCmdIntrHdlr(int ca)
{
    sceSifQword pkt[7];
    sceSifQword *src;
    volatile sceSifCmdHdr *hdr;
    CmdDataTable *table;
    int n, i;

    table = &_data_table;
    EE_EI();
    hdr = (sceSifCmdHdr *)table->pbuf;
    n = hdr->psize;
    if (n == 0)
        return 0;
    n = (n + 15) / 16;
    hdr->psize = 0;
    src = (sceSifQword *)hdr;
    for (i = 0; i < n; i++)
        pkt[i] = *src++;
    isceSifSetDChain();
    hdr = (sceSifCmdHdr *)pkt;
    if (hdr->cid < 0) {
        n = hdr->cid & 0x7fffffff;
        if (n < table->sys_size) {
            if (table->sys_cmd_buffer[n].func != 0)
                table->sys_cmd_buffer[n].func(pkt, table->sys_cmd_buffer[n].data);
        }
    } else {
        n = hdr->cid;
        if (n < table->size) {
            if (table->cmd_buffer[n].func != 0)
                table->cmd_buffer[n].func(pkt, table->cmd_buffer[n].data);
        }
    }
    return 0;
}
