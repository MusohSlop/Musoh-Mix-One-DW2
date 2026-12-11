#include "370_sifrpc.h"

static void _request_rdata(RpcOtherDataPkt *rdata, RpcDataTable *data)
{
    RpcRendPkt *pkt;

    pkt = (RpcRendPkt *)_sceRpcGetFPacket(data);
    pkt->pkt_addr = (unsigned int)rdata->pkt_addr;
    pkt->client = (unsigned int)rdata->receive;
    pkt->cid = 0x8000000c;
    isceSifSendCmd(0x80000008, pkt, 0x40, (void *)rdata->src, (void *)rdata->dest, rdata->size);
}
