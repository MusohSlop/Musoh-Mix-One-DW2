#include "370_sifrpc.h"

static void _request_call(RpcCallPkt *request, void *data)
{
    sceSifServeData *sd;
    sceSifQueueData *base;

    sd = (sceSifServeData *)request->call.server;
    base = sd->base;
    if (base->start == 0)
        base->start = sd;
    else
        base->end->link = sd;
    base->end = sd;
    {
        void *packet = (void *)request->call.pkt_addr;
        sceSifClientData *client = (sceSifClientData *)request->call.client;
        sd->paddr = packet;
        sd->client = client;
    }
    sd->fno = request->call.rpc_number;
    sd->size = request->call.send_size;
    sd->receive = (void *)request->call.receive;
    sd->rsize = request->call.recv_size;
    sd->rmode = request->call.rmode;
    sd->rid = request->call.rec_id;
    if (base->key >= 0 && base->active == 0)
        iWakeupThread(base->key);
}
