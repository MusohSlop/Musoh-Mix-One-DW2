#include "369_sifcmd.h"

void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, sif0_handleid);
}
