#include "369_sifcmd.h"

static void _change_addr(int *pkt, CmdDataTable *data)
{
    data->iopbuf = (void *)pkt[4];
}
