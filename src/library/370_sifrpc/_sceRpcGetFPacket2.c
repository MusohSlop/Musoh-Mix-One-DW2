#include "370_sifrpc.h"

void *_sceRpcGetFPacket2(RpcDataTable *rpc, int index)
{
    if (index < 0 || index >= rpc->client_table_len)
        return _sceRpcGetFPacket(rpc);
    return rpc->client_table + index * 64;
}
