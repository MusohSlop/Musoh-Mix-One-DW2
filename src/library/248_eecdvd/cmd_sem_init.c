#include "248_eecdvd.h"

void cmd_sem_init(void)
{
    struct SemaParam sp;

    if (ncmd_semid == -1 || scmd_semid == -1) {
        sp.option = 0;
        sp.initCount = 1;
        sp.maxCount = 1;
        ncmd_semid = CreateSema(&sp);
        scmd_semid = CreateSema(&sp);
        sp.initCount = 0;
        cb_semid = CreateSema(&sp);
        c_cb_sem = 0;
    }
}
