#include "370_sifrpc.h"

int sceSifCheckStatRpc(sceSifRpcData *cd)
{
    RpcPktHeader *pkt = (RpcPktHeader *)cd->paddr;

    if (pkt == 0)
        goto inactive;
    if (cd->pid != pkt->rpc_id)
        goto inactive;
    if (pkt->rec_id & 1)
        goto active;
inactive:
    return 0;
active:
    return 1;
}
