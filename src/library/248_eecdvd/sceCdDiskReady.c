/* Profile note: as 2.9-ee-991111a (the noreorder bind-retry short loops; 2.10 rejects them). Every
   semid load here follows a label or a filled delay slot, so gas 2.10 would not move it either. */
#include "248_eecdvd.h"

extern int _scmd_dr_bind;
extern sceSifClientData cddr;
extern int _dr_mode;

int sceCdDiskReady(int mode)
{
    int i;

    if (CD_debug > 0)
        printf("DiskReady 0\n");
    cmd_sem_init();
    if (scmd_semid != PollSema(scmd_semid))
        return 6;
    if (sceCdSyncS(1)) {
        SignalSema(scmd_semid);
        return 6;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059a, 0) < 0) {
                if (CD_debug > 0)
                    printf("Libcdvd bind err CdDiskReady\n");
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, scmdrdata, 4, 0, 0) < 0) {
        SignalSema(scmd_semid);
        return 6;
    }
    if (CD_debug > 0)
        printf("DiskReady ended\n");
    SignalSema(scmd_semid);
    return *(int *)CD_UNCACHED(scmdrdata);
}
