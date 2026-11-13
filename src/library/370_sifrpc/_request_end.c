#include "370_sifrpc.h"

static void _request_end(RpcRendPkt *request, void *data)
{
    sceSifClientData *client;

    switch (request->cid) {
    case 0x8000000a:
        client = (sceSifClientData *)request->client;
        if (client->func)
            client->func(client->para);
        break;
    case 0x80000009:
        client = (sceSifClientData *)request->client;
        client->serve = request->server;
        client->buff = request->buff;
        client->cbuff = request->cbuff;
        break;
    case 0x8000000c:
        break;
    }
    client = (sceSifClientData *)request->client;
    if (client->rpcd.tid >= 0)
        iSignalSema(client->rpcd.tid);
    _sceRpcFreePacket(client->rpcd.paddr);
    client->rpcd.paddr = 0;
}
