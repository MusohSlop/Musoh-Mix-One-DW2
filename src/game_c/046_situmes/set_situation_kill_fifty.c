#include "046_situmes.h"

void set_situation_kill_fifty(int side, int kind, int rank, int kills, float *pos)
{
    SituGroupInfo *group;
    int leader, count, other, i, name;

    if (rank >= 5)
        return;
    name = kind;
    situ_push_message(side == 0 ? 17 : 34, name, kills, pos[0], pos[1]);
    leader = group_info[0][0].data->name;
    if (side == 0 && kills / 50 * 50 % 1000 == 0 && leader != maindata.map) {
        situ_push_message(maindata.leader ? 18 : 19, leader, name, pos[0], pos[1]);
        change_total_morale(0, 899);
        return;
    }
    if (side == 1 && kills / 50 * 50 % 100 == 0) {
        situ_push_message(rand() % 2 + 35, leader, name, pos[0], pos[1]);
        return;
    }
    if ((rand() & 3) == 0 && leader != maindata.map) {
        if (side != 0)
            return;
        if (maindata.leader) {
            situ_push_message(rand() % 3 + 20, leader, name, pos[0], pos[1]);
            change_total_morale(0, 50);
            return;
        }
    }
    if (side != 0)
        return;
    maindata.rivals[side] = 0;
    group = group_info[0];
    for (i = 254; i >= 0; i--, group++) {
        if (group->data->name < 28 && group->data->appear != 4 && group->data->appear != 2
            && group->data->appear != 1 && !check_dead_for_leader(group) && group->data->name != name)
            maindata.rivals[side]++;
    }
    if (maindata.rivals[side] == 0)
        return;
    count = 0;
    leader = rand() % maindata.rivals[side];
    group = group_info[side];
    for (i = 0; i < 255; i++, group++) {
        if (group->data->name < 28 && group->data->appear != 4 && group->data->appear != 2
            && group->data->appear != 1 && !check_dead_for_leader(group)
            && (other = group->data->name) != name) {
            if (count == leader) {
                situ_push_message(unit_data_table[other][1] >= unit_data_table[name][1] ? 23 : 24,
                                  other, name, pos[0], pos[1]);
                return;
            }
            count++;
        }
    }
}
