#include "046_situmes.h"

void set_situation_morale_dead(SituGroupInfo *group, int target)
{
    SituGroupInfo *enemy, *helper;
    int enemy_name, name, army, home;

    if (target >= 255 || group->data->state >= 5)
        return;
    if (group_info[group->side ^ 1][target].data->state < 5)
        enemy = &group_info[group->side ^ 1][target];
    else
        enemy = &group_info[group->side ^ 1][group_info[group->side ^ 1][target].data->parent];
    if (!check_dead_for_leader(enemy)) {
        enemy_name = enemy->data->name;
        name = group->data->name;
        if (group->side == 0) {
            if (group->data->state == 1) {
                situ_push_message(49, enemy_name, name, group->x, group->z);
            } else {
                if ((maindata.map == 14 || maindata.map == 1) && name == 2)
                    situ_push_message(54, 0, 0, group->x, group->z);
                else if (maindata.map == 2 && name == 1)
                    situ_push_message(55, 0, 0, group->x, group->z);
                else if (maindata.map == 14 && name == 1)
                    situ_push_message(56, 0, 0, group->x, group->z);
                else if (maindata.map == 3 && name == 21)
                    situ_push_message(57, 0, 0, group->x, group->z);
                else if (maindata.map == 11 && name == 3)
                    situ_push_message(58, 0, 0, group->x, group->z);
                situ_push_message(50, name, enemy_name, group->x, group->z);
            }
        } else if (check_leader_killed_player(group)) {
            situ_push_message(9, enemy_name, name, group->x, group->z);
        } else {
            situ_push_message(10, enemy_name, name, group->x, group->z);
            if (!(rand() & 1)) {
                home = group_info[0][target].army;
                army = get_rand_army(0, home);
                if (army != home) {
                    helper = &group_info[0][(maindata.army[0] + army)->leader];
                    if (!check_dead_for_leader(helper)) {
                        name = helper->data->name;
                        situ_push_message(13, name, enemy_name, helper->x, helper->z);
                        change_army_morale(0, army, 50);
                    }
                }
            }
        }
    }
    change_army_morale(group->side ^ 1, group_info[group->side ^ 1][target].army, 100);
    if ((maindata.army[0] + group->army + group->side * 12)->leader == group->index)
        return;
    change_army_morale(group->side, group->army, -100);
}
