#include "369_sifcmd.h"

sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *db, int size)
{
    sceSifCmdData *old = _data_table.sys_cmd_buffer;
    _data_table.sys_cmd_buffer = db;
    _data_table.sys_size = size;
    return old;
}
