#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"

/* Compute both native strides from the whole roster. */
#define ARMY_ROSTER_ENTRY(side, army) \
    ((SituArmy *)((unsigned char *)&maindata.army + army * (int)sizeof(SituArmy) \
                  + side * (int)sizeof(maindata.army[0])))

void scenario_apear_army(int side, int army, int appear)
{
    SituGroupInfo *group;
    int cell[2];
    int mask;
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(group_info[side][ARMY_ROSTER_ENTRY(side, army)->leader].data)->appear == appear)
#else
    if (group_info[side][ARMY_ROSTER_ENTRY(side, army)->leader].data->appear == appear)
#endif
        ARMY_ROSTER_ENTRY(side, army)->appeared = maindata.time;
    group = group_info[side];
    for (i = 0; i < 255; i++, group++) {
        SituGroupData *ready;

        if (group->army != army)
            continue;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        ready = DW2_REL(group->data);
#else
        ready = group->data;
#endif
        if (ready->appear != appear)
            continue;
        group->hidden = 0;
        ready->appear = 0;
        map_info[group->map_x * 16 + group->map_y].groups[group->side]++;
        map_info[group->map_x * 16 + group->map_y].units[group->side] += group->soldiers;
        map_info[group->goal_x * 16 + group->goal_y].visit[group->side]++;
        (map_info + (group->goal_x * 16 + group->goal_y))->goals |= 1U << group->goal_bit;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (DW2_REL(group->data)->kind == 5) {
#else
        if (group->data->kind == 5) {
#endif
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
            mask = side == 0 ? 16 : 32;
            field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] |= mask;
        }
    }
}
