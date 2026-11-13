#include "024_ddinit.h"

void init_disp_model(void)
{
    unsigned short *data = sec_read(0x3871, 0x49);

    gCommonMotion.data = (char *)data;
    gCommonMotion.count = *data;
    gCommonMotion.flag = 1;
    gCommonMotion.attacks = 0;
    gCommonMotion.moves = 0;
    InitWeaponModel();
    InitHorseModel();
}
