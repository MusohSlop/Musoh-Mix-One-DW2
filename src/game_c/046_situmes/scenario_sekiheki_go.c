#include "046_situmes.h"

void scenario_sekiheki_go(void)
{
    SituGroupInfo *group, *target;
    SituArmy *army;
    int i, count, index, name;

    if (!algo_buff.flag[0]) {
        group = &group_info[0][0];
        algo_buff.flag[0] = 1;
        name = group->data->name;
        situ_push_message(133, name, 0, 0, 0);
        situ_push_message(134, name, 0, 0, 0);
        situ_push_message(135, name, 0, 0, 0);
    }
    if (!algo_buff.flag[1]) {
        if (!algo_buff.flag[2]) {
            army = maindata.army[0];
            count = 0;
            for (i = 0; i < 12; i++, army++) {
                if (!army->inactive && !check_dead_for_leader(&group_info[0][army->leader])
                    && army->state != 2)
                    count++;
            }
            if (count >= 3 || maindata.time >= 36000) {
                group = &group_info[0][0];
                name = group->data->name;
                situ_push_message(136, name, 0, 0, 0);
                algo_buff.flag[1] = 1;
            }
        } else {
            algo_buff.flag[1] = 1;
        }
    }
    if (!algo_buff.flag[2] && (maindata.player->kills >= 100 || maindata.time >= 54000)) {
        algo_buff.flag[2] = 1;
        situ_push_message(271, 0, 0, 0, 0);
        name = group_info[0][0].data->name;
        if (check_dead_for_leader(&group_info[0][7])) {
            situ_push_message(143, name, 0, 0, 0);
        } else {
            group = &group_info[0][0];
            name = group->data->name;
            situ_push_message(137, name, 0, 0, 0);
            situ_push_message(246, 0, group_info[0][2].army, 0, 0);
            if (!check_dead_for_leader(&group_info[1][6])) {
                if (maindata.map == 7) {
                    situ_push_message(141, name, 0, 70000.0f, 55000.0f);
                } else {
                    situ_push_message(140, name, 0, 70000.0f, 55000.0f);
                    group = &group_info[0][2];
                    situ_push_message(247, 0, group->army, 0, 0);
                }
            }
            situ_push_message(142, name, 0, 52500.0f, 52500.0f);
            situ_change_order(&group_info[0][7], -86);
            group = &group_info[1][10];
            situ_push_message(253, group->army, 2, 0, 0);
            situ_push_message(253, group[1].army, 2, 0, 0);
        }
    }
    if (!algo_buff.flag[3]) {
        SituGroupInfo *other;

        group = &group_info[1][10];
        other = group + 1;
        if (!check_dead_for_leader(group) && !check_dead_for_leader(other)
            && !check_dead_for_leader(group - 4)) {
            if (maindata.army[1][group_info[1][6].army].state != 2) {
                index = situ_push_message_index(138, 0, 0, group[1].x, other->z);
                situ_push_point(index, group->x, group->z);
                algo_buff.flag[3] = 1;
                target = &group_info[1][0];
                for (i = 0; i < 255; i++, target++) {
                    if (!target->hidden && target->data->kind == 2
                        && (target->army == group->army || target->army == other->army)) {
                        target->data->kind = 1;
                        situ_change_order(target, group_info[1][6].map_x << 4 | group_info[1][6].map_y);
                    }
                }
            }
        } else {
            algo_buff.flag[3] = 1;
        }
    }
    if (!algo_buff.flag[4]) {
        group = &group_info[0][7];
        if (check_dead_for_leader(group)) {
            situ_push_message(139, group[-7].data->name, 0, 0, 0);
            algo_buff.flag[4] = 1;
            algo_buff.flag[6] = 1;
            algo_buff.flag[7] = 1;
            algo_buff.flag[8] = 1;
            algo_buff.flag[5] = 1;
        }
    }
    if (!algo_buff.flag[5] && algo_buff.flag[2]) {
        SituGroupInfo *other;

        group = &group_info[0][7];
        if (!check_dead_for_leader(group - 6) && group->map_x == 10 && group->map_y == 10) {
            algo_buff.flag[5] = 1;
            algo_buff.flag[4] = 1;
            situ_push_message(144, 0, 0, group->x, group->z);
            maindata.result = 1;
            situ_push_message(272, 0, 0, 0, 0);
            situ_push_message(242, 1, 0, 0, 0);
            situ_push_message(145, 0, 0, 0, 0);
            situ_push_message(146, group[-7].data->name, 0, 0, 0);
            situ_push_message(241, 1, -100, 0, 0);
            other = &group_info[1][0];
            situ_push_message(241, 0, 100, 0, 0);
            situ_change_order(other, 93);
            other->data->appear = 3;
            algo_buff.time = maindata.time;
        }
    }
    if (!algo_buff.flag[6] && algo_buff.flag[5]) {
        SituGroupInfo *other;

        group = &group_info[1][0];
        if (maindata.time >= algo_buff.time + 18000 && group->map_x == 5 && group->map_y == 13
            && maindata.army[1][group->army].state != 2 && group->unit == 145) {
            algo_buff.flag[6] = 1;
            algo_buff.time = maindata.time;
            situ_push_message(273, 0, 0, 0, 0);
            other = group + 8;
            situ_push_message(247, 1, other->army, 0, 0);
            situ_push_message(147, 0, 0, other->x, other->z);
            situ_push_message(148, 0, 0, 0, 0);
            situ_push_message(149, 0, 0, group->x, group->z);
            situ_change_order(group, 13);
            group->data->appear = 3;
            situ_push_message(150, group_info[0][0].data->name, 0, 0, 0);
            target = &group_info[0][0];
            for (i = 0; i < 255; i++, target++) {
                if (target->data->kind == 2 || target->data->kind == 7) {
                    target->data->guard = 0;
                    target->data->kind = 1;
                }
            }
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[6] && group_info[1][0].map_x == 0 && group_info[1][0].map_y == 13) {
        algo_buff.flag[8] = 1;
        situ_push_message(151, 0, 0, 0, 0);
        situ_push_message(274, 0, 0, 5000.0f, 67500.0f);
        situ_push_message(152, group_info[0][0].data->name, 0, 0, 0);
        situ_push_message(263, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[9] && algo_buff.flag[10]) {
        algo_buff.flag[9] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
