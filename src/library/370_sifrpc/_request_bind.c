#include "370_sifrpc.h"

static void _request_bind(RpcBindPkt *bind, RpcDataTable *data)
{
    RpcRendPkt *rend;
    sceSifServeData *sd;

    rend = (RpcRendPkt *)_sceRpcGetFPacket(data);
    rend->pkt_addr = (unsigned int)bind->pkt_addr;
    rend->client = (unsigned int)bind->client;
    rend->cid = 0x80000009;
    sd = _search_svdata(bind->sid, data);
    if (sd == 0) {
        rend->server = 0;
        rend->buff = 0;
        rend->cbuff = 0;
    } else {
        rend->server = sd;
        rend->buff = sd->buff;
        rend->cbuff = sd->cbuff;
    }
    isceSifSendCmd(0x80000008, rend, 0x40, 0, 0, 0);
}
