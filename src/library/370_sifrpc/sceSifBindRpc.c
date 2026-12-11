#include "370_sifrpc.h"

int sceSifBindRpc(sceSifClientData *cd, unsigned int request, unsigned int mode)
{
    RpcBindPkt *bind;
    struct SemaParam sema;

    cd->command = 0;
    cd->serve = 0;
    bind = (RpcBindPkt *)_sceRpcGetPacket(&_data_table);
    if (bind == 0)
        return -1;
    cd->rpcd.paddr = bind;
    cd->rpcd.pid = bind->rpc_id;
    bind->sid = request;
    bind->pkt_addr = bind;
    bind->client = cd;
    if (!(mode & 1)) {
        sema.initCount = 0;
        sema.maxCount = 1;
        cd->rpcd.tid = CreateSema(&sema);
        if (cd->rpcd.tid < 0)
            return -3;
        if (sceSifSendCmd(0x80000009, bind, 0x40, 0, 0, 0) == 0)
            return -2;
        WaitSema(cd->rpcd.tid);
        DeleteSema(cd->rpcd.tid);
    } else {
        cd->rpcd.tid = -1;
        if (sceSifSendCmd(0x80000009, bind, 0x40, 0, 0, 0) == 0)
            return -2;
    }
    return 0;
}
