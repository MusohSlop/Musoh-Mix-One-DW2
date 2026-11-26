#include "046_situmes.h"
extern void SetMobjEventFlag(int);

void scenario_open_door_init(void)
{
    int i;

    for (i = 0; i < algo_buff.door->num; i++) {
        if (maindata.area == algo_buff.door->door[i].area) {
            /* flat cell index y + x * 33, as the original computes it */
            unsigned char *wall = &((unsigned char *)field_wall_data)[algo_buff.door->door[i].y + algo_buff.door->door[i].x * 33];

            if (*wall & 0xc) {
                algo_buff.flag[i] = 1;
                *wall &= 3;
                SetMobjEventFlag((unsigned char)(algo_buff.door->door[i].event + 246));
#if DW2_REGION >= DW2_REGION_US
                if (maindata.mode == 2 && i == 0)
#else
                if (maindata.mode == 2)
#endif
                    field_wall_data[10][29] &= 3;
            }
        }
    }
}
