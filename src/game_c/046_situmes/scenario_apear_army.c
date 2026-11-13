#include "046_situmes.h"

void scenario_apear_army(int side, int army, int appear)
{
    SituArmy *entry = &maindata.army[side][army];
    SituGroupInfo *group;
    int cell[2];
    int mask;
    int i;

    if (group_info[side][entry->leader].data->appear == appear)
        entry->appeared = maindata.time;
    mask = side == 0 ? 16 : 32;
    group = group_info[side];
    for (i = 254; i >= 0; i--, group++) {
        if (group->army != army)
            continue;
        if (group->data->appear != appear)
            continue;
        group->hidden = 0;
        group->data->appear = 0;
        map_info[group->map_x * 16 + group->map_y].groups[group->side]++;
        map_info[group->map_x * 16 + group->map_y].units[group->side] += group->soldiers;
        map_info[group->goal_x * 16 + group->goal_y].visit[group->side]++;
        (map_info + (group->goal_x * 16 + group->goal_y))->goals |= 1 << group->goal_bit;
        if (group->data->kind == 5) {
            cell[0] = group->data->cell >> 4;
            cell[1] = group->data->cell & 15;
            field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] |= mask;
        }
    }
}
