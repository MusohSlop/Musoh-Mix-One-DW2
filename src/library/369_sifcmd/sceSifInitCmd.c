/* Profile note: cc 2.9-ee-990721, as 2.9-ee-991111a (the two clear loops are noreorder short loops padded by 991111a). */
#include "369_sifcmd.h"
#include "ee_macros.h"

#define D_STAT   ((volatile unsigned int *)0x1000e010)
#define D5_CHCR  ((volatile unsigned int *)0x1000c000)

typedef struct { sceSifCmdHdr hdr; void *buf; } sceSifCmdCSData;

extern sceSifQword _packet_buffer[8];
extern sceSifQword _send_buffer[4];
extern sceSifCmdData _sys_buffer[32];
extern sceSifCmdCSData _csdata;
extern void FlushCache(int);
extern void sceSifSetDChain(void);
extern int AddDmacHandler(int, int (*)(int), int);
extern int EnableDmac(int);
extern unsigned int sceSifGetReg(unsigned int);
extern unsigned int sceSifSetReg(unsigned int, unsigned int);
extern unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern int _sceSifCmdIntrHdlr(int);
extern void _change_addr(void *, void *);
extern void _set_sreg(void *, void *);

void sceSifInitCmd(void)
{
    int i;

    EE_DI();
    _data_table.pbuf = (void *)((unsigned int)_packet_buffer | 0x20000000);
    _data_table.sbuf = (void *)((unsigned int)_send_buffer | 0x20000000);
    _data_table.iopbuf = 0;
    _data_table.sys_cmd_buffer = _sys_buffer;
    _data_table.sys_size = 32;
    _data_table.cmd_buffer = 0;
    _data_table.size = 0;
    _data_table.sreg = (int *)soft_reg;
    for (i = 0; i < 32; i++) {
        _sys_buffer[i].func = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++)
        soft_reg[i] = 0;
    _sys_buffer[0].func = _change_addr;
    _sys_buffer[0].data = &_data_table;
    _sys_buffer[1].func = _set_sreg;
    _sys_buffer[1].data = &_data_table;
    EE_EI();
    FlushCache(0);
    if ((*D_STAT & 0x20) != 0)
        *D_STAT = 0x20;
    if (!(*D5_CHCR & 0x100))
        sceSifSetDChain();
    sif0_handleid = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    _data_table.iopbuf = (void *)sceSifGetReg(0x80000000);
    if (_data_table.iopbuf) {
        _csdata.buf = _packet_buffer;
        sceSifSendCmd(0x80000000, &_csdata, 20, 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000))
        ;
    _data_table.iopbuf = (void *)sceSifGetReg(2);
    sceSifSetReg(0x80000000, (unsigned int)_data_table.iopbuf);
    sceSifSetReg(0x80000001, (unsigned int)&_data_table);
    _csdata.buf = _packet_buffer;
    _csdata.hdr.opt = 0;
    sceSifSendCmd(0x80000002, &_csdata, 20, 0, 0, 0);
}
