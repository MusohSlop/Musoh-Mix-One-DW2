#include "370_sifrpc.h"

int sceSifCheckStatRpc(sceSifRpcData *cd)
{
    RpcPktHeader *pkt = (RpcPktHeader *)cd->paddr;

    if (pkt == 0)
        return 0;
    if (cd->pid != pkt->rpc_id)
        return 0;
    if (pkt->rec_id & 1)
        return 1;
    return 0;
}
