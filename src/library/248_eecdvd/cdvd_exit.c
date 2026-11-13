#include "248_eecdvd.h"

void cdvd_exit(void)
{
    DeleteSema(ncmd_semid);
    DeleteSema(scmd_semid);
    DeleteSema(cb_semid);
    sceCdCbfunc_num = -1;
    iWakeupThread(cb_thid);
}
