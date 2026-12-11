#include "369_sifcmd.h"

void sceSifRemoveCmdHandler(unsigned int cid)
{
    if (cid & 0x80000000)
        _data_table.sys_cmd_buffer[cid & 0x7fffffff].func = 0;
    else
        _data_table.cmd_buffer[cid].func = 0;
}
