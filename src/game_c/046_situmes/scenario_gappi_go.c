#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "region.h"
#if DW2_PAL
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL(leader->data)->name;
#else
        name = leader->data->name;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group_info[0][0].data)->name;
#else
            name = group_info[0][0].data->name;
#endif
            situ_push_message(167, name, 0, leader->x, leader->z);
            situ_push_message(239, leader->army, 100, 0, 0);
            target = leader + 6;
            group = &group_info[0][0];
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (group->army == target->army && DW2_REL(group->data)->kind == 2) {
#else
                if (group->army == target->army && group->data->kind == 2) {
#endif
                    situ_change_order(target, leader->map_x << 4 | leader->map_y);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(target->data)->appear = 3;
#else
                    target->data->appear = 3;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group_info[0][0].data)->name;
#else
            name = group_info[0][0].data->name;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            situ_push_message(168, name, DW2_REL(leader->data)->name, leader->x, leader->z);
#else
            situ_push_message(168, name, leader->data->name, leader->x, leader->z);
#endif
            other = &group_info[0][0];
            group = other + 7;
            for (i = 0; i < 255; i++, other++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (other->army == group->army && DW2_REL(other->data)->kind == 2) {
#else
                if (other->army == group->army && other->data->kind == 2) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(other->data)->appear = 3;
#else
                    other->data->appear = 3;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                name = DW2_REL(group->data)->name;
#else
                name = group->data->name;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (DW2_REL(current->data)->kind == 2 && army_group->army != current->army)
#else
                if (current->data->kind == 2 && army_group->army != current->army)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(current->data)->kind = 1;
#else
                    current->data->kind = 1;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                name = DW2_REL(origin->data)->name;
#else
                name = origin->data->name;
#endif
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
