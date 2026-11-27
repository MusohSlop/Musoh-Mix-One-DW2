#include "024_ddinit.h"

void init_common_motion(void)
{
    Motion *motion = &gCommonMotion;
    unsigned short *data = sec_read(DDINIT_COMMON_MOTION_SEC, DDINIT_COMMON_MOTION_CNT);

    motion->data = (char *)data;
    motion->count = *data;
    motion->flag = 1;
    motion->attacks = 0;
    motion->moves = 0;
}
