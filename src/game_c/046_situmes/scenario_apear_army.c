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

    if (group_info[side][ARMY_ROSTER_ENTRY(side, army)->leader].data->appear == appear)
        ARMY_ROSTER_ENTRY(side, army)->appeared = maindata.time;
    group = group_info[side];
    for (i = 0; i < 255; i++, group++) {
        SituGroupData *ready;

        if (group->army != army)
            continue;
        ready = group->data;
        if (ready->appear != appear)
            continue;
        group->hidden = 0;
        ready->appear = 0;
        map_info[group->map_x * 16 + group->map_y].groups[group->side]++;
        map_info[group->map_x * 16 + group->map_y].units[group->side] += group->soldiers;
        map_info[group->goal_x * 16 + group->goal_y].visit[group->side]++;
        (map_info + (group->goal_x * 16 + group->goal_y))->goals |= 1U << group->goal_bit;
        if (group->data->kind == 5) {
            cell[0] = group->data->cell >> 4;
            cell[1] = group->data->cell & 15;
            mask = side == 0 ? 16 : 32;
            field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] |= mask;
        }
    }
}
