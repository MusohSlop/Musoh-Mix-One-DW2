#include "369_sifcmd.h"

void sceSifAddCmdHandler(unsigned int cid, sceSifCmdHandler func, void *data)
{
    if (cid & 0x80000000) {
        _data_table.sys_cmd_buffer[cid & 0x7fffffff].func = func;
        _data_table.sys_cmd_buffer[cid & 0x7fffffff].data = data;
    } else {
        _data_table.cmd_buffer[cid].func = func;
        _data_table.cmd_buffer[cid].data = data;
    }
}
