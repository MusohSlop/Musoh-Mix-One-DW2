#include "248_eecdvd.h"

int ncmd_prechk(void)
{
    int i;

    cmd_sem_init();
    if (PollSema(ncmd_semid) != ncmd_semid)
        return 0;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1)) {
        SignalSema(ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_rd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrd, 0x80000595, 0) < 0) {
                if (CD_debug > 0)
                    printf("Libcdvd bind err N CMD\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cdrd.serve != 0)
                break;
            i = 0x100000;
            while (i--)
                ;
        }
        _rd_bind = 0;
    }
    return 1;
}
