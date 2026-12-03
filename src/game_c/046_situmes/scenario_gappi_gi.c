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

void scenario_gappi_gi(void)
{
    SituGroupInfo *group, *target, *leader;
    int i, index, name;

    if (!algo_buff.flag[4]) {
        algo_buff.flag[4] = 1;
        target = &group_info[0][6];
        index = situ_push_message_index(178, 0, 0, target->x, target->z);
        target = &group_info[0][1];
        situ_push_point(index, target->x, target->z);
        target++;
        situ_push_message(179, 0, 0, target->x, target->z);
    }
    if (!algo_buff.flag[5]) {
        target = &group_info[1][3];
        if (maindata.army[1][target->army].state != 2 || maindata.time >= FR(10800)) {
            algo_buff.flag[5] = 1;
            if (algo_buff.flag[6])
                algo_buff.time = maindata.time;
            group = target + 6;
            situ_push_message(180, 0, 0, target[6].x, group->z);
            leader = target - 3;
            for (i = 0; i < 255; i++, leader++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (leader->army == group->army && DW2_REL(leader->data)->kind == 2) {
#else
                if (leader->army == group->army && leader->data->kind == 2) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(leader->data)->appear = 3;
#else
                    leader->data->appear = 3;
#endif
                    situ_change_order(leader, target->map_x << 4 | target->map_y);
                }
            }
        }
    }
    if (!algo_buff.flag[6]) {
        target = &group_info[1][2];
        group = target + 3;
        /* This trigger checks both army IDs in the first army row. */
        if (maindata.army[0][target->army].state != 2 || maindata.army[0][group->army].state != 2
            || maindata.time >= FR(18000)) {
            algo_buff.flag[6] = 1;
            if (algo_buff.flag[5])
                algo_buff.time = maindata.time;
            if (maindata.army[0][group->army].state != 2 && maindata.map != 24)
                target = &group_info[1][5];
            leader = &group_info[1][7];
            situ_push_message(181, 0, 0, leader->x, leader->z);
            group = leader - 7;
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (group->army == leader->army && DW2_REL(group->data)->kind == 2) {
#else
                if (group->army == leader->army && group->data->kind == 2) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->appear = 3;
#else
                    group->data->appear = 3;
#endif
                    situ_change_order(group, target->map_x << 4 | target->map_y);
                }
            }
        }
    }
    if (!algo_buff.flag[7]) {
        SituGroupInfo *member;

        if (maindata.map != 22) {
          int current_time;

          if (algo_buff.flag[5] && algo_buff.flag[6]
              && (current_time = maindata.time) >= algo_buff.time + FR(3600)) {
            algo_buff.flag[7] = 1;
            algo_buff.time = current_time;
            situ_push_message(182, 0, 0, 0, 0);
            situ_push_message(271, 0, 0, 33500.0f, 18500.0f);
            target = &group_info[0][5];
            situ_push_message(246, 0, target->army, 0, 0);
            group = &group_info[1][9];
            leader = &group_info[1][7];
            member = &group_info[1][0];
            for (i = 0; i < 255; i++, member++) {
                if (member->army == group->army || member->army == leader->army) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (DW2_REL(member->data)->kind == 2) {
#else
                    if (member->data->kind == 2) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(member->data)->kind = 1;
#else
                        member->data->kind = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(member->data)->appear = 0;
#else
                        member->data->appear = 0;
#endif
                        member->alert = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(member->data)->guard = 5;
#else
                        member->data->guard = 5;
#endif
                    }
                }
            }
          }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[7]) {
        int current_time = maindata.time;

        if (current_time >= algo_buff.time + FR(18000)) {
            algo_buff.time = current_time;
            algo_buff.flag[8] = 1;
            situ_push_message(274, 0, 0, 0, 0);
            situ_push_message(247, 1, group_info[1][0].army, 0, 0);
            situ_push_message(183, 0, 0, 0, 0);
            situ_push_message(184, 0, 0, 0, 0);
            group = &group_info[1][0];
            target = group;
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (DW2_REL(group->data)->kind == 2 && target->army != group->army)
#else
                if (group->data->kind == 2 && target->army != group->army)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->kind = 1;
#else
                    group->data->kind = 1;
#endif
            }
        }
    }
    if (!algo_buff.flag[9] && algo_buff.flag[8] && maindata.time >= algo_buff.time + FR(3600)) {
        algo_buff.flag[9] = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL(group_info[1][0].data)->name;
#else
        name = group_info[1][0].data->name;
#endif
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
