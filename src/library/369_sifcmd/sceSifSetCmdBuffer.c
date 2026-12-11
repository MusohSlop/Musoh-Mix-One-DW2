#include "369_sifcmd.h"

sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *db, int size)
{
    sceSifCmdData *old = _data_table.cmd_buffer;
    _data_table.cmd_buffer = db;
    _data_table.size = size;
    return old;
}
