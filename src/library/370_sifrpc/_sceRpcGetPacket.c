/* Profile note: cc 2.9-ee-990721 (EE_DI unit), as 2.10-ee-001003-1 (as sceSifGetNextRequest). */
#include "370_sifrpc.h"
#include "ee_macros.h"

void *_sceRpcGetPacket(RpcDataTable *rpc)
{
    RpcPacket *packet;
    int i, pid;

    EE_DI();
    packet = rpc->pkt_table;
    for (i = 0; i < rpc->pkt_table_len; i++, packet++) {
        if (!(packet->rec_id & 1)) {
            packet->rec_id = (i << 16) | 5;
            pid = ++rpc->pid;
            if (pid == 1)
                rpc->pid++;
            packet->rpc_id = pid;
            packet->pkt_addr = packet;
            EE_EI();
            return packet;
        }
    }
    EE_EI();
    return 0;
}
