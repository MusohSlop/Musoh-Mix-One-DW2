#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
extern void SetMobjEventFlag(int);

void scenario_open_door_init(void)
{
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    for (i = 0; i < DW2_REL(algo_buff.door)->num; i++) {
#else
    for (i = 0; i < algo_buff.door->num; i++) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (maindata.area == DW2_REL(algo_buff.door)->door[i].area) {
#else
        if (maindata.area == algo_buff.door->door[i].area) {
#endif
            /* flat cell index y + x * 33, as the original computes it */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            unsigned char *wall = &((unsigned char *)field_wall_data)[DW2_REL(algo_buff.door)->door[i].y + DW2_REL(algo_buff.door)->door[i].x * 33];
#else
            unsigned char *wall = &((unsigned char *)field_wall_data)[algo_buff.door->door[i].y + algo_buff.door->door[i].x * 33];
#endif

            if (*wall & 0xc) {
                algo_buff.flag[i] = 1;
                *wall &= 3;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                SetMobjEventFlag((unsigned char)(DW2_REL(algo_buff.door)->door[i].event + 246));
#else
                SetMobjEventFlag((unsigned char)(algo_buff.door->door[i].event + 246));
#endif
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
