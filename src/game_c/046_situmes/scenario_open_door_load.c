/* US-only (SLUS_200.79 0x267e28): the Japanese build has no scenario_open_door_load. Reopens the
   doors algo_buff.flag marks as open when a stage is loaded from a save (scenario_open_door_init
   without the area and wall tests). */
#include "046_situmes.h"

#if DW2_REGION >= DW2_REGION_US
extern void SetMobjEventFlag(int);

void scenario_open_door_load(void)
{
    int i;

    for (i = 0; i < algo_buff.door->num; i++) {
        if (algo_buff.flag[i]) {
            unsigned char *wall = &((unsigned char *)field_wall_data)[algo_buff.door->door[i].y + algo_buff.door->door[i].x * 33];

            *wall &= 3;
            SetMobjEventFlag((unsigned char)(algo_buff.door->door[i].event + 246));
            if (maindata.mode == 2 && i == 0)
                field_wall_data[10][29] &= 3;
        }
    }
}
#endif
