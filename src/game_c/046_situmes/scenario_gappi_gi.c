#include "046_situmes.h"

void scenario_gappi_gi(void)
{
    SituGroupInfo *group, *leader, *target;
    int i, index, name;

    if (!algo_buff.flag[4]) {
        algo_buff.flag[4] = 1;
        group = &group_info[0][6];
        index = situ_push_message_index(178, 0, 0, group->x, group->z);
        group = &group_info[0][1];
        situ_push_point(index, group->x, group->z);
        group = &group_info[0][2];
        situ_push_message(179, 0, 0, group->x, group->z);
    }
    if (!algo_buff.flag[5]) {
        leader = &group_info[1][3];
        if (maindata.army[1][leader->army].state != 2 || maindata.time >= 10800) {
            algo_buff.flag[5] = 1;
            if (algo_buff.flag[6])
                algo_buff.time = maindata.time;
            target = leader + 6;
            situ_push_message(180, 0, 0, target->x, target->z);
            group = &group_info[1][0];
            for (i = 0; i < 255; i++, group++) {
                if (group->army == target->army && group->data->kind == 2) {
                    group->data->appear = 3;
                    group->data->order = leader->map_x << 4 | leader->map_y;
                    group->alert = 0;
                }
            }
        }
    }
    if (!algo_buff.flag[6]) {
        target = &group_info[1][2];
        leader = target + 3;
        if (maindata.army[1][target->army].state != 2 || maindata.army[1][leader->army].state != 2
            || maindata.time >= 18000) {
            algo_buff.flag[6] = 1;
            if (algo_buff.flag[5])
                algo_buff.time = maindata.time;
            if (maindata.army[1][leader->army].state != 2 && maindata.map != 24)
                target = &group_info[1][5];
            leader = &group_info[1][7];
            situ_push_message(181, 0, 0, leader->x, leader->z);
            group = &group_info[1][0];
            for (i = 0; i < 255; i++, group++) {
                if (group->army == leader->army && group->data->kind == 2) {
                    group->data->appear = 3;
                    group->data->order = target->map_x << 4 | target->map_y;
                    group->alert = 0;
                }
            }
        }
    }
    if (!algo_buff.flag[7]) {
        if (maindata.map == 22) {
            algo_buff.flag[7] = 1;
        } else if (algo_buff.flag[5] && algo_buff.flag[6] && maindata.time >= algo_buff.time + 3600) {
            algo_buff.time = maindata.time;
            algo_buff.flag[7] = 1;
            situ_push_message(182, 0, 0, 0, 0);
            situ_push_message(271, 0, 0, 33500.0f, 18500.0f);
            leader = &group_info[0][5];
            situ_push_message(246, 0, leader->army, 0, 0);
            target = &group_info[1][9];
            leader = &group_info[1][7];
            group = &group_info[1][0];
            for (i = 0; i < 255; i++, group++) {
                if (group->army == target->army || group->army == leader->army) {
                    if (group->data->kind == 2) {
                        group->data->kind = 1;
                        group->data->appear = 0;
                        group->alert = 1;
                        group->data->guard = 5;
                    }
                }
            }
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[7] && maindata.time >= algo_buff.time + 18000) {
        algo_buff.time = maindata.time;
        algo_buff.flag[8] = 1;
        situ_push_message(274, 0, 0, 0, 0);
        situ_push_message(247, 1, group_info[1][0].army, 0, 0);
        situ_push_message(183, 0, 0, 0, 0);
        situ_push_message(184, 0, 0, 0, 0);
        leader = &group_info[1][0];
        group = leader;
        for (i = 0; i < 255; i++, group++) {
            if (group->data->kind == 2 && leader->army != group->army)
                group->data->kind = 1;
        }
    }
    if (!algo_buff.flag[9] && algo_buff.flag[8] && maindata.time >= algo_buff.time + 3600) {
        algo_buff.flag[9] = 1;
        name = group_info[1][0].data->name;
        situ_push_message(185, name, 0, 0, 0);
        situ_push_message(273, 0, 0, 58500.0f, 38500.0f);
        situ_push_message(246, 1, group_info[1][6].army, 0, 0);
        situ_push_message(240, group_info[1][6].army, 100, 0, 0);
        situ_push_message(254, 1, 6, 0, 0);
        situ_push_message(186, 0, 0, 0, 0);
        situ_push_message(187, name, 0, 0, 0);
        situ_push_message(241, 0, -100, 0, 0);
    }
    if (!algo_buff.flag[11] && algo_buff.flag[12]) {
        algo_buff.flag[11] = 1;
        situ_push_message(257, 1, 0, 0, 0);
    }
}
