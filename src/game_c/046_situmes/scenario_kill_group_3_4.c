#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"

static void scenario_kill_group_3_4(int side)
{
    int mask = !side ? 16 : 32;
    SituGroupInfo *group = group_info[side];
    int cell[2];
    int i, r;

    for (i = 254; i >= 0; i--, group++) {
        if (group->hidden)
            continue;
        if (group->index == 72) {
            scenario_kill_group_one(group);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            cell[0] = DW2_REL(group->data)->cell >> 4;
#else
            cell[0] = group->data->cell >> 4;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            cell[1] = DW2_REL(group->data)->cell & 15;
#else
            cell[1] = group->data->cell & 15;
#endif
            field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] &= ~mask;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (DW2_REL(group->data)->state == 5 || DW2_REL(group->data)->state == 6) {
#else
        if (group->data->state == 5 || group->data->state == 6) {
#endif
            if (group->map_x >= 2) {
                if (group->map_x < 10) {
                    if (group->map_y >= 8) {
                        if (group->map_y < 12) {
                            r = rand() % 4;
                            if (r < 3)
                                scenario_kill_group_one(group);
                        }
                    }
                }
            }
        }
    }
}
