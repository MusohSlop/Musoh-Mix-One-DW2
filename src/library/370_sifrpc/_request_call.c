#include "370_sifrpc.h"

static void _request_call(RpcCallPkt *request, void *data)
{
    sceSifServeData *sd;
    sceSifQueueData *base;

    sd = request->server;
    base = sd->base;
    if (base->start == 0)
        base->start = sd;
    else
        base->end->link = sd;
    base->end = sd;
    sd->paddr = request->pkt_addr;
    sd->client = request->client;
    sd->fno = request->rpc_number;
    sd->size = request->send_size;
    sd->receive = request->receive;
    sd->rsize = request->recv_size;
    sd->rmode = request->rmode;
    sd->rid = request->rec_id;
    if (base->key >= 0 && base->active == 0)
        iWakeupThread(base->key);
}
