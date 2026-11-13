#include "046_situmes.h"

void scenario_koukin_enemy(void)
{
    SituGroupInfo *leader;

    if (!algo_buff.flag[5]) {
        algo_buff.flag[5] = 1;
        situ_push_message(61, 0, 0, group_info[0][0].x, group_info[0][0].z);
        if (maindata.map == 27) {
            SituGroupInfo *group = group_info[1];
            int i;

            for (i = 0; i < 255; i++, group++) {
                if (!group->hidden)
                    group->alert = 1;
            }
        }
    }
    if (!algo_buff.flag[6] && check_dead_for_leader_down(&group_info[0][7])) {
        SituGroupInfo *group;
        int i;

        algo_buff.flag[6] = 1;
        group = group_info[0];
        leader = &group_info[0][5];
        for (i = 0; i < 255; i++, group++) {
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.flag[7] && check_dead_for_leader_down(&group_info[0][6])) {
        SituGroupInfo *group;
        int i;

        algo_buff.flag[7] = 1;
        group = group_info[0];
        leader = &group_info[0][11];
        for (i = 0; i < 255; i++, group++) {
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.flag[8] && check_dead_for_leader_down(&group_info[0][10])) {
        SituGroupInfo *group;
        int i;

        algo_buff.flag[8] = 1;
        group = group_info[0];
        leader = &group_info[0][4];
        for (i = 0; i < 255; i++, group++) {
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
                group->data->kind = 1;
        }
    }
    if (!algo_buff.flag[9]) {
        if ((check_dead_for_leader_down(&group_info[0][5]) && check_dead_for_leader_down(&group_info[0][11])
             && check_dead_for_leader_down(&group_info[0][4]))
            || check_dead_for_leader_down(&group_info[0][3])) {
            SituGroupInfo *group;
            int i;

            situ_push_message(62, 0, 0, group_info[1][0].x, group_info[1][0].z);
            algo_buff.flag[9] = 1;
            group = group_info[0];
            for (i = 0; i < 255; i++, group++) {
                if (group->data->kind == 2 || group->data->kind == 7) {
                    group->data->kind = 1;
                    group->data->guard = 0;
                }
            }
        }
    }
}
