#include "046_situmes.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif

void scenario_gappi_go(void)
{
    SituGroupInfo *group, *leader;
    int i, index, name;

    if (!algo_buff.flag[4]) {
        algo_buff.flag[4] = 1;
        leader = &group_info[0][0];
        name = leader->data->name;
        situ_push_message(162, name, 0, 0, 0);
        situ_push_message(163, name, 0, 0, 0);
        situ_push_message(164, name, 0, 37500.0f, 37500.0f);
        situ_push_message(165, name, 0, 42500.0f, 37500.0f);
        index = situ_push_message_index(166, name, 0, 62500.0f, 22500.0f);
        situ_push_point(index, 22500.0f, 67500.0f);
    }
    if (!algo_buff.flag[5]) {
        SituGroupInfo *target;

        leader = &group_info[0][3];
        if (maindata.army[0][leader->army].state != 2 || maindata.time >= FR(10800)) {
            algo_buff.flag[5] = 1;
            if (algo_buff.flag[6])
                algo_buff.time = maindata.time;
            name = group_info[0][0].data->name;
            situ_push_message(167, name, 0, leader->x, leader->z);
            situ_push_message(239, leader->army, 100, 0, 0);
            target = leader + 6;
            group = &group_info[0][0];
            for (i = 0; i < 255; i++, group++) {
                if (group->army == target->army && group->data->kind == 2) {
                    situ_change_order(target, leader->map_x << 4 | leader->map_y);
                    target->data->appear = 3;
                    target->alert = 0;
                }
            }
        }
    }
    if (!algo_buff.flag[6]) {
        SituGroupInfo *other;

        leader = &group_info[0][2];
        other = leader + 3;
        if ((maindata.army[0][leader->army].state != 2 && maindata.map != 7)
            || (maindata.army[0][other->army].state != 2 && maindata.map != 24)
            || maindata.time >= FR(18000)) {
            algo_buff.flag[6] = 1;
            if (algo_buff.flag[5])
                algo_buff.time = maindata.time;
            if (maindata.army[0][other->army].state != 2 && maindata.map != 24)
                leader = &group_info[0][5];
            name = group_info[0][0].data->name;
            situ_push_message(168, name, leader->data->name, leader->x, leader->z);
            other = &group_info[0][0];
            group = other + 7;
            for (i = 0; i < 255; i++, other++) {
                if (other->army == group->army && other->data->kind == 2) {
                    other->data->appear = 3;
                    situ_change_order(other, leader->map_x << 4 | leader->map_y);
                }
            }
            if (maindata.map != 7)
                situ_push_message(239, group_info[0][2].army, 100, 0, 0);
            if (maindata.map != 24) {
                leader = &group_info[0][5];
                situ_push_message(239, leader->army, 100, 0, 0);
            }
        }
    }
    if (!algo_buff.flag[7] && algo_buff.flag[5] && algo_buff.flag[6]
        && maindata.time >= algo_buff.time + FR(3600)) {
        algo_buff.flag[7] = 1;
        situ_push_message(169, 0, 0, 0, 0);
        leader = &group_info[1][5];
        situ_push_message(271, 0, 0, 33500.0f, 18500.0f);
        situ_push_message(246, 1, leader->army, 0, 0);
        situ_push_message(240, leader->army, 100, 0, 0);
        situ_push_message(254, 1, 5, 0, 0);
        situ_push_message(170, 0, 0, leader->x, leader->z);
        situ_push_message(241, 0, -100, 0, 0);
        algo_buff.time = maindata.time;
        if (maindata.leader) {
            group = &group_info[0][1];
            for (i = 1; i < 19; i++, group++) {
                if (maindata.leader == i || check_dead_for_leader(group))
                    continue;
                break;
            }
            if (i < 19) {
                name = group->data->name;
                leader = &group_info[0][0];
                situ_push_message(unit_data_table[maindata.map][1] < unit_data_table[name][1] ? 171 : 172,
                                  name, maindata.map, leader->x, leader->z);
            }
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[7] && maindata.leader && group_info[0][0].mode == 2) {
        algo_buff.flag[8] = 1;
        situ_push_message(274, 0, 0, 0, 0);
        situ_push_message(247, 0, group_info[0][0].army, 0, 0);
        situ_push_message(173, 0, 0, 0, 0);
        situ_push_message(174, 0, 0, 0, 0);
        {
            SituGroupInfo *army_group = group_info[1];
            SituGroupInfo *current = army_group;
            for (i = 0; i < 255; i++, current++) {
                if (current->data->kind == 2 && army_group->army != current->army)
                    current->data->kind = 1;
            }
        }
    }
    if (!algo_buff.flag[9]) {
        if (maindata.map != 25) {
            if (algo_buff.flag[7]
                && ((!map_info[183].groups[1] && !map_info[184].groups[1] && !map_info[199].groups[1]
                     && !map_info[200].groups[1])
                    || maindata.time >= algo_buff.time + FR(3600))) {
                SituGroupInfo *origin = group_info[0];
                algo_buff.flag[9] = 1;
                name = origin->data->name;
                situ_push_message(175, name, 0, 0, 0);
                situ_push_message(273, 0, 0, 58500.0f, 38500.0f);
                situ_push_message(246, 0, group_info[0][6].army, 0, 0);
                situ_push_message(176, name, 0, 0, 0);
                situ_push_message(241, 1, -100, 0, 0);
            }
        } else {
            algo_buff.flag[9] = 1;
        }
    }
    if (!algo_buff.flag[11] && algo_buff.flag[12]) {
        algo_buff.flag[11] = 1;
        situ_push_message(256, 1, 0, 0, 0);
    }
}
