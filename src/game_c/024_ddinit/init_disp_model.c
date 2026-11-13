#include "024_ddinit.h"

void init_disp_model(void)
{
    Motion *motion = &gCommonMotion;
    unsigned short *data = sec_read(0x3871, 0x49);

    motion->data = (char *)data;
    motion->count = *data;
    motion->flag = 1;
    motion->attacks = 0;
    motion->moves = 0;
    InitWeaponModel();
    InitHorseModel();
}
