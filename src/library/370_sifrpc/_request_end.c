#include "370_sifrpc.h"

#define REQ_CLIENT(r) ((sceSifClientData *)(r)->client)

static void _request_end(RpcRendPkt *request, void *data)
{
    sceSifClientData *client, *tail;
    switch (request->cid) {
    case 0x8000000a:
        client = REQ_CLIENT(request);
        if (client->func)
            client->func(client->para);
        break;
    case 0x80000009:
        client = REQ_CLIENT(request);
        client->serve = request->server;
        client->buff = request->buff;
        client->cbuff = request->cbuff;
        break;
    case 0x8000000c:
        break;
    }
    tail = REQ_CLIENT(request);
    if (tail->rpcd.tid >= 0)
        iSignalSema(tail->rpcd.tid);
    _sceRpcFreePacket(tail->rpcd.paddr);
    tail->rpcd.paddr = 0;
}
