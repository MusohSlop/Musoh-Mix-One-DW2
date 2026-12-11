#include "370_sifrpc.h"

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode)
{
    RpcOtherDataPkt *pkt;
    struct SemaParam sema;

    pkt = (RpcOtherDataPkt *)_sceRpcGetPacket(&_data_table);
    if (pkt == 0)
        return -1;
    rd->rpcd.paddr = pkt;
    rd->rpcd.pid = pkt->rpc_id;
    pkt->src = (unsigned int)src;
    pkt->dest = (unsigned int)dest;
    pkt->size = size;
    pkt->pkt_addr = pkt;
    pkt->receive = rd;
    if (!(mode & 1)) {
        sema.initCount = 0;
        sema.maxCount = 1;
        rd->rpcd.tid = CreateSema(&sema);
        if (rd->rpcd.tid < 0)
            return -3;
        if (sceSifSendCmd(0x8000000c, pkt, 0x40, 0, 0, 0) == 0)
            return -2;
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
    } else {
        rd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000c, pkt, 0x40, 0, 0, 0) == 0)
            return -2;
    }
    return 0;
}
