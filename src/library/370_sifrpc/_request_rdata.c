#include "370_sifrpc.h"

static void _request_rdata(RpcOtherDataPkt *rdata, RpcDataTable *data)
{
    RpcRendPkt *pkt;

    pkt = (RpcRendPkt *)_sceRpcGetFPacket(data);
    pkt->pkt_addr = rdata->pkt_addr;
    pkt->client = (sceSifClientData *)rdata->receive;
    pkt->cid = 0x8000000c;
    isceSifSendCmd(0x80000008, pkt, 0x40, rdata->src, rdata->dest, rdata->size);
}
