#include "370_sifrpc.h"

int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_func, void *end_para)
{
    RpcCallPkt *call;
    struct SemaParam sema;

    call = (RpcCallPkt *)_sceRpcGetPacket(&_data_table);
    if (call == 0)
        return -1;
    cd->para = end_para;
    cd->rpcd.paddr = call;
    cd->rpcd.pid = call->rpc_id;
    cd->func = end_func;
    call->rpc_number = fno;
    call->send_size = ssize;
    call->receive = receive;
    call->recv_size = rsize;
    call->pkt_addr = call;
    call->client = cd;
    call->server = cd->serve;
    if (!(mode & 2)) {
        if (ssize > 0)
            sceSifWriteBackDCache(send, ssize);
        if (rsize > 0 && send != receive)
            sceSifWriteBackDCache(receive, rsize);
    }
    if (mode & 1) {
        if (end_func)
            call->rmode = 1;
        else
            call->rmode = 0;
        cd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000a, call, 0x40, send, cd->buff, ssize))
            return 0;
        return -2;
    }
    sema.initCount = 0;
    sema.maxCount = 1;
    cd->rpcd.tid = CreateSema(&sema);
    if (cd->rpcd.tid < 0)
        return -3;
    call->rmode = 1;
    if (sceSifSendCmd(0x8000000a, call, 0x40, send, cd->buff, ssize) == 0)
        return -2;
    WaitSema(cd->rpcd.tid);
    DeleteSema(cd->rpcd.tid);
    return 0;
}
