#include "370_sifrpc.h"

void *_sceRpcGetFPacket(RpcDataTable *rpc)
{
    int index;
    unsigned char *p;

    index = rpc->rdata_table_idx % rpc->rdata_table_len;
    p = rpc->rdata_table + index * 64;
    rpc->rdata_table_idx = index + 1;
    return p;
}
