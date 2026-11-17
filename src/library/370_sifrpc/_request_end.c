#include "370_sifrpc.h"

#define REQ_CLIENT(r) ((sceSifClientData *)(r)->client)

static void _request_end(RpcRendPkt *request, void *data)
{
    sceSifClientData *client;

    switch (request->cid) {
    case 0x8000000a:
        {
            sceSifEndFunc func = REQ_CLIENT(request)->func;
            if (func)
                func(REQ_CLIENT(request)->para);
        }
        break;
    case 0x80000009:
        REQ_CLIENT(request)->serve = request->server;
        REQ_CLIENT(request)->buff = request->buff;
        REQ_CLIENT(request)->cbuff = request->cbuff;
        break;
    case 0x8000000c:
        break;
    }
    client = REQ_CLIENT(request);
    if (client->rpcd.tid >= 0)
        iSignalSema(client->rpcd.tid);
    _sceRpcFreePacket(client->rpcd.paddr);
    client->rpcd.paddr = 0;
}
