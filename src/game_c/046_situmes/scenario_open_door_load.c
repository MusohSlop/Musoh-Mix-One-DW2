#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
/* US-only (SLUS_200.79 0x267e28): the Japanese build has no scenario_open_door_load. Reopens the
   doors algo_buff.flag marks as open when a stage is loaded from a save (scenario_open_door_init
   without the area and wall tests). */
#include "046_situmes.h"

#if DW2_REGION >= DW2_REGION_US
extern void SetMobjEventFlag(int);

void scenario_open_door_load(void)
{
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    for (i = 0; i < DW2_REL(algo_buff.door)->num; i++) {
#else
    for (i = 0; i < algo_buff.door->num; i++) {
#endif
        if (algo_buff.flag[i]) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            unsigned char *wall = &((unsigned char *)field_wall_data)[DW2_REL(algo_buff.door)->door[i].y + DW2_REL(algo_buff.door)->door[i].x * 33];
#else
            unsigned char *wall = &((unsigned char *)field_wall_data)[algo_buff.door->door[i].y + algo_buff.door->door[i].x * 33];
#endif

            *wall &= 3;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            SetMobjEventFlag((unsigned char)(DW2_REL(algo_buff.door)->door[i].event + 246));
#else
            SetMobjEventFlag((unsigned char)(algo_buff.door->door[i].event + 246));
#endif
            if (maindata.mode == 2 && i == 0)
                field_wall_data[10][29] &= 3;
        }
    }
}
#endif
