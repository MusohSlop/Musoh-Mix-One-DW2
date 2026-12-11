/* Profile note: cc 2.9-ee-990721 (EE_DI unit). */
#include "370_sifrpc.h"
#include "ee_macros.h"

/* file statics of sifrpc.c */
extern unsigned char _packet_buffer[];
extern unsigned char _free_buffer[];
extern unsigned char _free_buffer2[];
extern void _request_end(void *, void *);
extern void _request_bind(void *, void *);
extern void _request_call(void *, void *);
extern void _request_rdata(void *, void *);

#define RPC_UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

void sceSifInitRpc(unsigned int mode)
{
    unsigned int *cmdp;

    if (_sceSifInitCheck)
        return;
    _sceSifInitCheck = 1;
    sceSifInitCmd();
    EE_DI();
    _data_table.pkt_table = RPC_UNCACHED(_packet_buffer);
    _data_table.pkt_table_len = 32;
    _data_table.unused1 = 0;
    _data_table.unused2 = 0;
    _data_table.rdata_table = RPC_UNCACHED(_free_buffer);
    _data_table.rdata_table_len = 32;
    _data_table.client_table = RPC_UNCACHED(_free_buffer2);
    _data_table.client_table_len = 32;
    _data_table.rdata_table_idx = 0;
    _data_table.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &_data_table);
    sceSifAddCmdHandler(0x80000009, _request_bind, &_data_table);
    sceSifAddCmdHandler(0x8000000a, _request_call, &_data_table);
    sceSifAddCmdHandler(0x8000000c, _request_rdata, &_data_table);
    EE_EI();
    if (sceSifGetReg(0x80000002))
        return;
    cmdp = (unsigned int *)(_packet_buffer + 64);
    cmdp[3] = 1;
    sceSifSendCmd(0x80000002, cmdp, 16, 0, 0, 0);
    while (sceSifGetSreg(0) == 0)
        ;
    sceSifSetReg(0x80000002, 1);
}
