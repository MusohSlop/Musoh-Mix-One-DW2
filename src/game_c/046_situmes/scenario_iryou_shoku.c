#include "046_situmes.h"

void scenario_iryou_shoku(void)
{
    SituGroupInfo *other;
    int i, index, found;

    if (!algo_buff.flag[0]) {
        SituGroupInfo *target;
        SituGroupInfo *group;

        algo_buff.flag[0] = 1;
        group = &group_info[0][2];
        situ_push_message(201, 0, 0, group->x, group->z);
        target = &group_info[1][5];
        situ_push_message(202, 0, 0, target->x, target->z);
        other = &group_info[0][0];
        for (i = 0; i < 255; i++, other++) {
            if (other->army == group_info[0][1].army && other->data->kind != 3)
                other->data->guard = 5;
        }
        situ_push_message(203, 0, 0, 50000.0f, 45000.0f);
        situ_push_message(204, 0, 0, group_info[1][2].x, group_info[1][2].z);
    }
    if (!algo_buff.flag[1]) {
        SituGroupInfo *group;

        group = &group_info[0][3];
        if (!check_dead_for_leader(group)) {
            if (check_dead_for_leader_down(group - 1)) {
                situ_push_message(205, 0, 0, 0, 0);
                situ_push_message(239, group->army, 200, 0, 0);
                algo_buff.flag[1] = 1;
            }
        } else {
            algo_buff.flag[1] = 1;
        }
    }
    if (!algo_buff.flag[2]) {
        SituGroupInfo *group;

        group = &group_info[0][2];
        if (!check_dead_for_leader(group)) {
            if (check_dead_for_leader_down(group + 1)) {
                situ_push_message(206, 0, 0, 0, 0);
                situ_push_message(239, group->army, 300, 0, 0);
                algo_buff.flag[2] = 1;
            }
        } else {
            algo_buff.flag[2] = 1;
        }
    }
    if (!algo_buff.flag[3]) {
        SituGroupInfo *group;

        group = &group_info[1][1];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(&group_info[0][3])
            && !check_dead_for_leader(&group_info[0][15])) {
            other = &group_info[0][0];
            if ((maindata.army[0][other[1].army].contact >> group_info[1][5].army) & 1) {
                algo_buff.flag[3] = 1;
                algo_buff.time = maindata.time;
                situ_push_message(246, 1, group_info[1][1].army, 0, 0);
                situ_push_message(207, 0, 0, 31500.0f, 73500.0f);
                situ_push_message(208, 0, 0, 0, 0);
                for (i = 0; i < 255; i++, other++) {
                    if (!other->hidden && (i == 15 || other->data->parent == 15)) {
                        situ_change_order(other, 30);
                        other->data->appear = 3;
                        other->data->guard = 1;
                    }
                }
            }
        } else {
            algo_buff.flag[3] = 1;
        }
    }
    if (!algo_buff.flag[4]) {
        SituGroupInfo *group;

        group = &group_info[1][2];
        if (algo_buff.flag[3]) {
            if (!check_dead_for_leader(group)) {
                if (maindata.time >= algo_buff.time + 3600) {
                    algo_buff.flag[4] = 1;
                    situ_push_message(209, 0, 0, 0, 0);
                    situ_push_message(210, 0, 0, 0, 0);
                    situ_push_message(246, 1, group->army, 0, 0);
                }
            } else {
                algo_buff.flag[4] = 1;
            }
        }
    }
    if (!algo_buff.flag[5]) {
        SituGroupInfo *target;
        SituGroupInfo *group;

        group = &group_info[1][2];
        if (algo_buff.flag[4] && !check_dead_for_leader(group) && !check_dead_for_leader(&group_info[0][3])) {
            found = 0;
            other = &group_info[1][125];
            for (i = 125; i < 128; i++, other++) {
                if (!other->hidden && other->alert) {
                    found = 1;
                    break;
                }
            }
            if (group_info[1][2].unit == 145 && found) {
                algo_buff.flag[5] = 1;
                situ_push_message(211, 0, 0, 0, 0);
                maindata.retreat = 1;
                index = situ_push_message_index(271, 0, 0, 20000.0f, 30000.0f);
                situ_push_point(index, 20000.0f, 15000.0f);
                situ_push_point(index, 35000.0f, 30000.0f);
                situ_push_point(index, 35000.0f, 15000.0f);
                situ_push_message(243, 54, 98, 0, 0);
                target = &group_info[0][3];
                situ_push_message(212, 0, 0, target->x, target->z);
                situ_push_message(239, target->army, -200, 0, 0);
                situ_push_message(241, 0, -100, 0, 0);
                group = &group_info[1][2];
                situ_push_message(213, 0, 0, group->x, group->z);
                situ_push_message(214, 0, 0, 0, 0);
                other = &group_info[1][0];
                for (i = 0; i < 255; i++, other++) {
                    if (!other->hidden && other->army == group->army) {
                        other->data->guard = 3;
                        other->data->kind = 1;
                    }
                }
                other = &group_info[0][0];
                for (i = 0; i < 255; i++, other++) {
                    if (!other->hidden && (i == 15 || other->data->parent == 15)) {
                        other->data->appear = 0;
                        other->alert = 1;
                        other->data->guard = 2;
                    }
                }
            }
        }
    }
    if (!algo_buff.flag[6]) {
        SituGroupInfo *group;

        group = &group_info[1][2];
        if (!check_dead_for_leader(group)) {
            if (group->map_x == 4 && group->map_y == 8) {
                algo_buff.flag[6] = 1;
                situ_push_message(274, 1, 2, 15000.0f, 50000.0f);
                situ_push_message(215, 0, 0, 0, 0);
            }
        } else {
            algo_buff.flag[6] = 1;
        }
    }
    if (!algo_buff.flag[7] && algo_buff.flag[6]) {
        SituGroupInfo *target;

        if (field_wall_data[1][17] & 0x10) {
            if (field_wall_data[3][31] & 0x10 && group_info[0][0].map_x == 2 && group_info[0][0].map_y == 13) {
                target = &group_info[1][0];
                other = target;
                for (i = 0; i < 255; i++, other++) {
                    if (!other->hidden && other->army == target->army && other->map_x == 2 && other->map_y == 13) {
                        algo_buff.flag[7] = 1;
                        situ_push_message(273, 0, 0, 75000.0f, 57500.0f);
                        situ_push_message(247, 0, group_info[0][8].army, 0, 0);
                        situ_push_message(216, 0, 0, 0, 0);
                        break;
                    }
                }
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[9]) {
        algo_buff.flag[8] = 1;
        situ_push_message(257, 1, 0, 0, 0);
    }
}
