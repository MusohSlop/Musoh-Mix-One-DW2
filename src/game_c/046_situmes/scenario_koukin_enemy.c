#include "046_situmes.h"

void scenario_koukin_enemy(void)
{
    SituGroupInfo *group;
    int i;

    if (!algo_buff.done[0]) {
        algo_buff.done[0] = 1;
        situ_push_message(61, 0, 0, group_info[0][0].x, group_info[0][0].z);
        if (maindata.map == 27) {
            group = group_info[1];
            for (i = 254; i >= 0; i--, group++) {
                if (!group->hidden)
                    group->alert = 1;
            }
        }
    }
    if (!algo_buff.done[1] && check_dead_for_leader_down(&group_info[0][7])) {
        algo_buff.done[1] = 1;
        group = group_info[0];
        for (i = 254; i >= 0; i--, group++) {
            if (group->army == group_info[0][5].army
                && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.done[2] && check_dead_for_leader_down(&group_info[0][6])) {
        algo_buff.done[2] = 1;
        group = group_info[0];
        for (i = 254; i >= 0; i--, group++) {
            if (group->army == group_info[0][11].army
                && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.done[3] && check_dead_for_leader_down(&group_info[0][10])) {
        algo_buff.done[3] = 1;
        group = group_info[0];
        for (i = 254; i >= 0; i--, group++) {
            if (group->army == group_info[0][4].army
                && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.done[4]) {
        if ((check_dead_for_leader_down(&group_info[0][5]) && check_dead_for_leader_down(&group_info[0][11])
             && check_dead_for_leader_down(&group_info[0][4]))
            || check_dead_for_leader_down(&group_info[0][3])) {
            situ_push_message(62, 0, 0, group_info[1][0].x, group_info[1][0].z);
            algo_buff.done[4] = 1;
            group = group_info[0];
            for (i = 254; i >= 0; i--, group++) {
                if (group->data->kind == 2 || group->data->kind == 7) {
                    group->data->kind = 1;
                    group->data->guard = 0;
                }
            }
        }
    }
}
