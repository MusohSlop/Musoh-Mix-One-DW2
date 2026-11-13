#include "046_situmes.h"

void scenario_kanto_enemy(void)
{
    SituGroupInfo *other;
    float dx, dz;
    int i;

    if (!algo_buff.flag[3]) {
        algo_buff.flag[3] = 1;
        situ_push_message(98, 0, 0, 0, 0);
        situ_push_message(99, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[4]) {
        SituGroupInfo *leader = &group_info[0][1];

        if (maindata.army[0][leader->army].state != 2) {
            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
            situ_push_message(100, 0, 0, leader->x, leader->z);
            situ_push_message(101, 0, 0, 0, 0);
            leader++;
            other = leader - 2;
            for (i = 0; i < 255; i++, other++) {
                if (leader->army == other->army)
                    other->data->hold = 0;
            }
        }
    }
    if (!algo_buff.flag[5]) {
        SituGroupInfo *group = &group_info[0][1];

        if (check_dead_for_leader_down(group)) {
            SituGroupInfo *next;

            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
            situ_push_message(100, 0, 0, 0, 0);
            situ_push_message(102, 0, 0, 0, 0);
            other = group - 1;
            next = group + 1;
            for (i = 0; i < 255; i++, other++) {
                if (next->army == other->army)
                    other->data->hold = 0;
            }
        }
    }
    if (!algo_buff.flag[6]) {
        other = &group_info[1][18];
        if (!check_dead_for_leader(other) && !check_dead_for_leader(&group_info[0][12])
            && !check_dead_for_leader(&group_info[0][13])) {
            SituGroupInfo *group = &group_info[0][0];

            for (i = 0; i < 255; i++, group++) {
                if (!group->hidden && (group->data->parent == 12 || group->data->parent == 13)) {
                    dx = other->x - group->x;
                    dz = other->z - group->z;
                    if (dx * dx + dz * dz <= 64000000.0f) {
                        algo_buff.flag[6] = 1;
                        situ_push_message(260, 7, 1, 0, 0);
                        situ_push_message(250, 1, other->army, 0, 0);
                        situ_push_message(103, 0, 0, 0, 0);
                        situ_push_message(104, 0, 0, 0, 0);
                        situ_push_message(97, 1, 0, 0, 0);
                    }
                }
            }
        }
    }
    if (algo_buff.flag[7]) {
        SituGroupInfo *leader = &group_info[1][18];
        int army = leader->army;
        SituGroupInfo *group = &group_info[1][0];

        for (i = 0; i < 255; i++, group++) {
            if (!group->hidden && group->army == army && group->data->cell)
                group->mode = 4;
        }
    }
    if (!algo_buff.flag[8]) {
        SituGroupInfo *group = &group_info[0][2];

        if (maindata.map != 18) {
            if (maindata.army[0][group->army].contact) {
                SituGroupInfo *leader;

                algo_buff.flag[8] = 1;
                situ_push_message(105, 0, 0, 0, 0);
                situ_push_message(106, 0, 0, 0, 0);
                leader = group - 2;
                other = leader;
                for (i = 0; i < 255; i++, other++) {
                    if (leader->army == other->army)
                        other->data->hold = 0;
                }
            }
        } else {
            algo_buff.flag[8] = 1;
        }
    }
    if (!algo_buff.flag[9]) {
        if (maindata.map != 18) {
            SituGroupInfo *group = &group_info[0][6];

            if (!check_dead_for_leader(group)) {
                SituGroupInfo *leader = group - 6;

                if (leader->unit == 145) {
                    SituGroupInfo *other = leader;

                    for (i = 0; i < 255; i++, other++) {
                        if (!other->hidden && leader->army == other->army
                            && other->map_x == 9 && other->map_y == 3) {
                            algo_buff.flag[9] = 1;
                            situ_push_message(273, 0, 0, 47500.0f, 17500.0f);
                            break;
                        }
                    }
                }
            }
        } else {
            algo_buff.flag[9] = 1;
        }
    }
    if (!algo_buff.flag[10]) {
        SituGroupInfo *group = &group_info[0][6];

        if (check_dead_for_leader_down(group) && group[-6].unit == 145) {
            algo_buff.flag[10] = 1;
            algo_buff.flag[11] = 1;
            situ_push_message(271, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(241, 0, -300, 0, 0);
        }
    }
    if (!algo_buff.flag[11] && algo_buff.flag[9]) {
        SituGroupInfo *group = &group_info[1][1];

        if (check_dead_for_leader_down(group) || check_dead_for_leader_down(group + 1)
            || check_dead_for_leader_down(group + 3) || check_dead_for_leader_down(group + 14)) {
            SituGroupInfo *leader;

            algo_buff.flag[10] = 1;
            algo_buff.flag[11] = 1;
            situ_push_message(107, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(271, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(246, 1, group_info[1][12].army, 0, 0);
            leader = &group_info[0][6];
            situ_push_message(245, 0, leader->army, 0, 0);
            situ_push_message(108, 0, 0, leader->x, leader->z);
            situ_push_message(241, 0, -300, 0, 0);
        }
    }
    if (!algo_buff.flag[12] && (algo_buff.flag[10] || algo_buff.flag[11])) {
        SituGroupInfo *group;

        algo_buff.flag[12] = 1;
        situ_push_message(109, 0, 0, group_info[0][0].x, group_info[0][0].z);
        situ_push_message(110, 0, 0, group_info[0][0].x, group_info[0][0].z);
        group = &group_info[1][0];
        for (i = 0; i < 255; i++, group++) {
            if (!group->hidden && group->data->kind != 4 && group->data->kind != 5) {
                group->data->kind = 1;
                group->data->guard = 0;
            }
        }
    }
    if (!algo_buff.flag[13] && algo_buff.flag[12]) {
        SituGroupInfo *group;

        algo_buff.flag[13] = 1;
        group = &group_info[0][200];
        situ_push_message(249, 0, group->army, 0, 0);
        situ_push_message(111, 0, 0, group->x, group->z);
    }
    if (!algo_buff.flag[14] && algo_buff.flag[15]) {
        algo_buff.flag[14] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
