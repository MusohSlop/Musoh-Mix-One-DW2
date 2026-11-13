#include "248_eecdvd.h"

int scmd_prechk(void)
{
    int i;

    cmd_sem_init();
    if (scmd_semid != PollSema(scmd_semid))
        return 0;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSyncS(1)) {
        SignalSema(scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrc, 0x80000593, 0) < 0) {
                if (CD_debug > 0)
                    printf("Libcdvd bind err S cmd\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cdrc.serve != 0)
                break;
            i = 0x100000;
            while (i--)
                ;
        }
        _scmd_bind = 0;
    }
    return 1;
}
