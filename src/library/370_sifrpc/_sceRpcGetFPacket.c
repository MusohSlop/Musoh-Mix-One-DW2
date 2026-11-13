#include "370_sifrpc.h"

void *_sceRpcGetFPacket(RpcDataTable *rpc)
{
    int index;
    index = rpc->rdata_table_idx % rpc->rdata_table_len;
    rpc->rdata_table_idx = index + 1;
    return rpc->rdata_table + index * 64;
}
