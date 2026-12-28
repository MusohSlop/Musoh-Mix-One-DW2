#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: the events go by where the PS2 would have each group (DW2_PS2_OFF_FIELD) */
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif

void scenario_sekiheki_go(void)
{
    SituGroupInfo *group, *target;
    SituArmy *army;
    SituGroupInfo *other;   /* flag-3 loop cursor, also the queue-253 reorder pointer (t1 in both) */
    int i, count, index, name;

    if (!algo_buff.flag[0]) {
        group = &group_info[0][0];
        algo_buff.flag[0] = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL(group->data)->name;
#else
        name = group->data->name;
#endif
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
            if (count >= 3 || maindata.time >= FR(36000)) {
                group = &group_info[0][0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                name = DW2_REL(group->data)->name;
#else
                name = group->data->name;
#endif
                situ_push_message(136, name, 0, 0, 0);
                algo_buff.flag[1] = 1;
            }
        } else {
            algo_buff.flag[1] = 1;
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (!algo_buff.flag[2] && (SITU_PLAYER->kills >= 100 || maindata.time >= FR(54000))) {
#else
    if (!algo_buff.flag[2] && (maindata.player->kills >= 100 || maindata.time >= FR(54000))) {
#endif
        algo_buff.flag[2] = 1;
        situ_push_message(271, 0, 0, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL(group_info[0][0].data)->name;
#else
        name = group_info[0][0].data->name;
#endif
        if (check_dead_for_leader(&group_info[0][7])) {
            situ_push_message(143, name, 0, 0, 0);
        } else {
            group = &group_info[0][0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group->data)->name;
#else
            name = group->data->name;
#endif
            situ_push_message(137, name, 0, 0, 0);
            situ_push_message(246, 0, group_info[0][2].army, 0, 0);
            if (!check_dead_for_leader(&group_info[1][6])) {
                if (maindata.map == 7) {
                    situ_push_message(141, name, 0, 70000.0f, 55000.0f);
                } else {
                    group = &group_info[0][2];
                    situ_push_message(140, name, 0, 70000.0f, 55000.0f);
                    situ_push_message(247, 0, group->army, 0, 0);
                }
            }
            situ_push_message(142, name, 0, 52500.0f, 52500.0f);
            /* The reinforcement armies (group_info[1][10] and [1][11]) are read relative to the reordered
               group, as the original folds them into its base register (the shared loop cursor). */
            other = &group_info[0][7];
            situ_change_order(other, -86);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* Both reinforcements are in the second army's 255-entry row. */
            situ_push_message(253, group_info[1][10].army, 2, 0, 0);
            situ_push_message(253, group_info[1][11].army, 2, 0, 0);
#else
            situ_push_message(253, other[258].army, 2, 0, 0);
            situ_push_message(253, other[259].army, 2, 0, 0);
#endif
        }
    }
    if (!algo_buff.flag[3]) {
        SituGroupInfo *leader;

        group = &group_info[1][10];
        target = group + 1;
        if (!check_dead_for_leader(group) && !check_dead_for_leader(target)
            && !check_dead_for_leader(group - 4)) {
            if (maindata.army[1][group[-4].army].state != 2) {
                index = situ_push_message_index(138, 0, 0, group[1].x, target->z);
                situ_push_point(index, group->x, group->z);
                algo_buff.flag[3] = 1;
                other = &group_info[1][0];
                leader = &group_info[1][6];
                for (i = 0; i < 255; i++, other++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!other->hidden && DW2_REL(other->data)->kind == 2
#else
                    if (!other->hidden && other->data->kind == 2
#endif
                        && (other->army == group->army || other->army == target->army)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(other->data)->kind = 1;
#else
                        other->data->kind = 1;
#endif
                        situ_change_order(other, leader->map_x << 4 | leader->map_y);
                    }
                }
            }
        } else {
            algo_buff.flag[3] = 1;
        }
    }
    if (!algo_buff.flag[4]) {
        /* Own pointer, so target's live range stays in flag 3 and the flag base gets s1. */
        SituGroupInfo *rival = &group_info[0][7];

        if (check_dead_for_leader(rival)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(rival[-7].data)->name;
#else
            name = rival[-7].data->name;
#endif
            situ_push_message(139, name, 0, 0, 0);
            algo_buff.flag[8] = 1;
            algo_buff.flag[7] = 1;
            algo_buff.flag[6] = 1;
            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
        }
    }
    if (!algo_buff.flag[5] && algo_buff.flag[2]) {

        group = &group_info[0][7];
        if (!check_dead_for_leader(group - 6) && group->map_x == 10 && group->map_y == 10) {
            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
#if DW2_REGION >= DW2_REGION_US
            algo_buff.flag[10] = 1;
#endif
            situ_push_message(144, 0, 0, group->x, group->z);
            maindata.result = 1;
            situ_push_message(272, 0, 0, 0, 0);
            situ_push_message(242, 1, 0, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group[-7].data)->name;
#else
            name = group[-7].data->name;
#endif
            situ_push_message(145, 0, 0, 0, 0);
            situ_push_message(146, name, 0, 0, 0);
            situ_push_message(241, 1, -100, 0, 0);
            situ_push_message(241, 0, 100, 0, 0);
            group = &group_info[1][0];
            situ_change_order(group, 93);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_REL(group->data)->appear = 3;
#else
            group->data->appear = 3;
#endif
            algo_buff.time = maindata.time;
        }
    }
    if (!algo_buff.flag[6] && algo_buff.flag[5]) {
        int current_time = maindata.time;

        group = &group_info[1][0];
        if (current_time >= algo_buff.time + FR(18000) && group->map_x == 5 && group->map_y == 13
            && maindata.army[1][group->army].state != 2 && DW2_PS2_OFF_FIELD(group, group->unit)) {
            algo_buff.time = current_time;
            algo_buff.flag[6] = 1;
            situ_push_message(273, 0, 0, 0, 0);
            group += 8;
            situ_push_message(247, 1, group->army, 0, 0);
            situ_push_message(147, 0, 0, group->x, group->z);
            situ_push_message(148, 0, 0, 0, 0);
            group -= 8;
            situ_push_message(149, 0, 0, group->x, group->z);
            situ_change_order(group, 13);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_REL(group->data)->appear = 3;
#else
            group->data->appear = 3;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group_info[0][0].data)->name;
#else
            name = group_info[0][0].data->name;
#endif
            situ_push_message(150, name, 0, 0, 0);
            group = &group_info[0][0];
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7) {
#else
                if (group->data->kind == 2 || group->data->kind == 7) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->guard = 0;
#else
                    group->data->guard = 0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->kind = 1;
#else
                    group->data->kind = 1;
#endif
                }
            }
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[6]) {
        group = &group_info[1][0];
        if (group->map_x == 0 && group->map_y == 13) {
            algo_buff.flag[8] = 1;
            situ_push_message(151, 0, 0, 0, 0);
            situ_push_message(274, 0, 0, 5000.0f, 67500.0f);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            name = DW2_REL(group_info[0][0].data)->name;
#else
            name = group_info[0][0].data->name;
#endif
            situ_push_message(152, name, 0, 0, 0);
            situ_push_message(263, 0, 0, 0, 0);
        }
    }
    if (!algo_buff.flag[9] && algo_buff.flag[SITU_GO_POWER_FLAG]) {
        algo_buff.flag[9] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
