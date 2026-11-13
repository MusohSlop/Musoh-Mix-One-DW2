/* Profile note: as 2.9-ee-991111a (noreorder bind-retry short loops; no semid load here needs gas 2.10). */
#include "248_eecdvd.h"

extern int GetThreadId(void);
extern int _sf_bind, _ncmd_bind, _scmd_dr_bind, _scmd_bk_bind, _it_bind;
extern sceSifClientData cdit;
extern int _i_mode;
extern void cdvd_exit(void);

int sceCdInit(int mode)
{
    int i;

    if (sceCdSyncS(1))
        return 0;
    sceSifInitRpc(0);
    my_thid = GetThreadId();
    _sf_bind = -1;
    _rd_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    _scmd_bk_bind = -1;
    _it_bind = -1;
    while (1) {
        if (sceSifBindRpc(&cdit, 0x80000592, 0) < 0) {
            if (CD_debug > 0)
                printf("Libcdvd bind err CD_Init\n");
            i = 0x100000;
            while (i--)
                ;
            continue;
        }
        if (cdit.serve != 0) {
            _it_bind = 0;
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    _i_mode = mode;
    sceSifWriteBackDCache(&_i_mode, 4);
    if (sceSifCallRpc(&cdit, 0, 0, &_i_mode, 4, 0, 0, 0, 0) < 0)
        return 0;
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    case 5:
        if (CD_debug > 0)
            printf("Libcdvd Exit\n");
        cdvd_exit();
        ncmd_semid = -1;
        scmd_semid = -1;
        cb_semid = -1;
        goto end;
    }
    cmd_sem_init();
end:
    return 1;
}
