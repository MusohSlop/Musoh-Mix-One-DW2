#include "046_situmes.h"
extern void set_and_change_unit_cnt(int side, int soldiers);
extern void dead_check(SituGroupInfo *group, int flag);

void scenario_kill_group_one(SituGroupInfo *group)
{
    if (group->unit == 145) {
        set_and_change_unit_cnt(group->side, group->soldiers);
        map_info[group->map_x * 16 + group->map_y].units[group->side] -= group->soldiers;
        group->soldiers = 0;
        group->count2a = 0;
        group->wait = 0;
        group->count2c = 0;
        dead_check(group, 0);
    } else {
        group->mode = 4;
    }
}
