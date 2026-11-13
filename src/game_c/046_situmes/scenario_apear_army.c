#include "046_situmes.h"

void scenario_apear_army(int side, int army, int appear)
{
    SituGroupInfo *group;
    int cell[2];
    int mask;
    int i;

    if (group_info[side][(maindata.army[0] + army + side * 12)->leader].data->appear == appear)
        (maindata.army[0] + army + side * 12)->appeared = maindata.time;
    group = group_info[side];
    mask = side == 0 ? 16 : 32;
    for (i = 0; i < 255; i++, group++) {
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
