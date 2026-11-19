#include "046_situmes.h"

void scenario_kanto_allies(void)
{
    SituGroupInfo *group, *other;
    float dx, dz, ex, ez;
    int i, found;

    if (!algo_buff.flag[3]) {
        group = &group_info[0][15];
        algo_buff.flag[3] = 1;
        situ_push_message(85, 0, 0, group->x, group->z);
        group -= 14;
        situ_push_message(86, 0, 0, group->x, group->z);
        group++;
        situ_push_message(87, 0, 0, group->x, group->z);
    }
    if (!algo_buff.flag[4]) {
        group = &group_info[1][2];
        if (maindata.time == 18000 || maindata.army[1][group->army].contact) {
            algo_buff.flag[4] = 1;
            if (!check_dead_for_leader(group)) {
                situ_push_message(88, 0, 0, group->x, group->z);
                other = group - 2;
                for (i = 0; i < 255; i++, other++) {
                    if (group->army == other->army)
                        other->data->hold = 0;
                }
            }
        }
    }
    if (!algo_buff.flag[5]) {
        group = &group_info[1][1];
        if (check_dead_for_leader(group) || check_dead_for_leader(&group_info[0][15])) {
            other = group - 1;
            algo_buff.flag[5] = 1;
            algo_buff.time = maindata.time;
            situ_push_message(89, 0, 0, (group - 1)->x, other->z);
            group = other;
            for (i = 0; i < 255; i++, group++) {
                if (other->army == group->army)
                    group->data->hold = 0;
            }
        }
    }
    if (!algo_buff.flag[6]) {
        if (maindata.map != 11 && !check_dead_for_leader(group = &group_info[1][6]) && !check_dead_for_leader(group + 1)) {
            other = group - 6;
            if (algo_buff.flag[5]) {
                found = 0;
                for (i = 0; i < 255; i++, other++) {
                    if (!other->hidden && other->map_x == 8 && other->map_y == 3)
                        found = 1;
                }
                if (maindata.time >= algo_buff.time + 7200 && found) {
                    other = &group_info[1][0];
                    algo_buff.flag[6] = 1;
                    algo_buff.time = maindata.time;
                    situ_push_message(273, 0, 0, 47500.0f, 17500.0f);
                    if (!algo_buff.flag[7]) {
                        other += 6;
                        situ_push_message(90, 0, 0, other->x, other->z);
                        algo_buff.flag[7] = 1;
                    }
                }
            }
        } else {
            algo_buff.flag[6] = 1;
            algo_buff.flag[11] = 1;
            algo_buff.flag[12] = 1;
        }
    }
    if (!algo_buff.flag[7]) {
        group = &group_info[1][6];
        if (!check_dead_for_leader(group)) {
            if (check_dead_for_leader_down(group - 5) && check_dead_for_leader_down(group - 4)) {
                situ_push_message(90, 0, 0, group->x, group->z);
                algo_buff.flag[7] = 1;
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8]) {
        group = &group_info[1][6];
        if (check_dead_for_leader(group) && group_info[1][0].unit == 145) {
            algo_buff.flag[8] = 1;
            situ_push_message(271, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(241, 1, -300, 0, 0);
            other = group - 6;
            dx = group_info[1][0].x;
            situ_push_message(93, 0, 0, dx, other->z);
            situ_push_message(94, 0, 0, dx, other->z);
            other = &group_info[0][0];
            for (i = 0; i < 255; i++, other++) {
                if (!other->hidden && other->data->rank != 2 && other->data->rank != 3) {
                    other->data->kind = 1;
                    other->data->guard = 0;
                }
            }
        }
    }
    if (!algo_buff.flag[9]) {
        SituGroupInfo *target;

        other = group_info[0];
        group = &group_info[1][12];
        target = &group_info[1][13];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(target)
            && !check_dead_for_leader(other + 18)) {
            for (i = 0; i < 255; i++, other++) {
                if (!other->hidden && other->data->parent == 18) {
                    float x = other->x;
                    float z = other->z;

                    ex = target->x - x;
                    ez = target->z - z;
                    dx = group->x - x;
                    dz = group->z - z;
                    if (dx * dx + dz * dz <= 64000000.0f || ex * ex + ez * ez <= 64000000.0f) {
                        algo_buff.flag[9] = 1;
                        situ_push_message(260, 10, 1, 0, 0);
                        situ_push_message(250, 1, group->army, 0, 0);
                        situ_push_message(91, 0, 0, 0, 0);
                        situ_push_message(92, 0, 0, 0, 0);
                        situ_push_message(97, 14, 0, 0, 0);
                        break;
                    }
                }
            }
        }
    }
    if (algo_buff.flag[10]) {
        int army;
        SituGroupInfo *other;
        group = &group_info[1][12];
        other = group - 12;
        army = group->army;
        for (i = 0; i < 255; i++, other++) {
            if (!other->hidden && other->army == army && other->data->cell)
                other->mode = 4;
        }
    }
    if (!algo_buff.flag[11] && !algo_buff.flag[12]) {
        if (algo_buff.flag[6]) {
            group = &group_info[1][6];
            if (check_dead_for_leader(group)) {
                algo_buff.flag[11] = 1;
                algo_buff.flag[12] = 1;
                algo_buff.flag[13] = 1;
            } else if (maindata.time >= algo_buff.time + 3600) {
                other = group - 6;
                if (!(rand() & 1)) {
                    situ_push_message(272, 0, 0, 49200.0f, 14500.0f);
                    situ_push_message(259, 1, 21, 0, 0);
                    situ_push_message(95, 0, 0, 49200.0f, 14500.0f);
                    situ_push_message(247, 1, other->army, 0, 0);
                    algo_buff.flag[11] = 1;
                } else {
                    situ_push_message(274, 0, 0, 50500.0f, 17500.0f);
                    situ_push_message(96, 0, 0, 50500.0f, 17500.0f);
                    situ_push_message(246, 1, other->army, 0, 0);
                    algo_buff.flag[12] = 1;
                }
            }
        }
    }
    if (algo_buff.flag[11] && !algo_buff.flag[13] && !(maindata.time & 1)) {
        other = &group_info[0][0];
        for (i = 0; i < 255; i++, other++) {
            if (!other->hidden && other->unit == 145 && other->map_x == 11 && other->map_y == 3)
                other->wait--;
        }
    }
    if (!algo_buff.flag[13] && algo_buff.flag[11] && !algo_buff.flag[12]
        && check_dead_for_leader(&group_info[1][141])) {
        algo_buff.flag[13] = 1;
        situ_push_message(259, 0, 21, 0, 0);
    }
    if (!algo_buff.flag[14]) {
        SituGroupInfo *target, *leader;

        group = &group_info[1][1];
        if (check_dead_for_leader_down(group)) {
            target = &group_info[0][18];
            other = &group_info[0][0];
            leader = &group_info[0][3];
            group = &group_info[0][5];
            for (i = 0; i < 255; i++, other++) {
                if (!other->hidden && (other->army == leader->army || other->army == group->army
                                       || other->army == target->army))
                    other->alert = 1;
            }
        }
    }
    if (!algo_buff.flag[15] && algo_buff.flag[16]) {
        algo_buff.flag[15] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
