#include "370_sifrpc.h"

void _sceRpcFreePacket(void *packet)
{
    RpcPktHeader *p = (RpcPktHeader *)packet;
    p->rpc_id = 0;
    p->rec_id &= ~1;
}
