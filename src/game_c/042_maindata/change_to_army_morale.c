#include "042_maindata.h"

void change_to_army_morale(int side, int index, int morale)
{
    Army *army = &maindata.army[side][index];
    GroupInfo *group;
    int leader, kind, before, diff;

    if (army->inactive) {
        return;
    }
    leader = army->leader;
    group = &group_info[side][leader];
    kind = group->data->appear;
    if (kind == 1 || kind == 2 || kind == 4) {
        return;
    }
    before = army->morale / 100;
    army->morale = morale;
    if ((short)morale >= 900) {
        army->morale = 899;
    } else if ((short)morale <= 0) {
        army->morale = 1;
    }
    if (side) {
        diff = army->morale / 100 - before;
        if (diff > 0) {
            set_situation_data(48, group->data->name, 0, group->x, group->z);
            return;
        }
        if (diff < 0) {
            set_situation_data(16, group->data->name, 0, group->x, group->z);
            return;
        }
    } else if (leader != maindata.leader) {
        diff = army->morale / 100 - before;
        if (diff > 0) {
            set_situation_data(25, group->data->name, 0, group->x, group->z);
            return;
        }
        if (diff < 0) {
            set_situation_data(39, group->data->name, 0, group->x, group->z);
            return;
        }
    }
}
