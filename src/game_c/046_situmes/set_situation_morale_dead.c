#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"

void set_situation_morale_dead(SituGroupInfo *group, int target)
{
    SituGroupInfo *enemy, *helper;
    int enemy_name, name, army, home;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (target >= 255 || DW2_REL(group->data)->state >= 5)
#else
    if (target >= 255 || group->data->state >= 5)
#endif
        return;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(group_info[group->side ^ 1][target].data)->state < 5)
#else
    if (group_info[group->side ^ 1][target].data->state < 5)
#endif
        enemy = &group_info[group->side ^ 1][target];
    else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        enemy = &group_info[group->side ^ 1][DW2_REL(group_info[group->side ^ 1][target].data)->parent];
#else
        enemy = &group_info[group->side ^ 1][group_info[group->side ^ 1][target].data->parent];
#endif
    if (!check_dead_for_leader(enemy)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        enemy_name = DW2_REL(enemy->data)->name;
#else
        enemy_name = enemy->data->name;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL(group->data)->name;
#else
        name = group->data->name;
#endif
        if (group->side == 0) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(group->data)->state == 1) {
#else
            if (group->data->state == 1) {
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        name = DW2_REL(helper->data)->name;
#else
                        name = helper->data->name;
#endif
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
