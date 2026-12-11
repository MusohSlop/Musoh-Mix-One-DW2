#include "369_sifcmd.h"

static void _set_sreg(int *pkt, CmdDataTable *data)
{
    data->sreg[pkt[4]] = pkt[5];
}
