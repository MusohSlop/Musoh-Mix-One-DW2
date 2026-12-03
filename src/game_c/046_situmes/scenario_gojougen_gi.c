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

static __inline__ void situ_wake(SituGroupInfo *group, int kind, unsigned int order)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->order = order;
#else
    group->data->order = order;
#endif
    group->alert = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->appear = 0;
#else
    group->data->appear = 0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->kind = kind;
#else
    group->data->kind = kind;
#endif
}

void scenario_gojougen_gi(void)
{
    SituGroupInfo *group, *other, *leader;
    int i, index;

    if (!algo_buff.flag[5]) {
        algo_buff.flag[5] = 1;
        index = situ_push_message_index(228, 0, 0, 2500.0f, 27500.0f);
        situ_push_point(index, 17500.0f, 2500.0f);
        situ_push_point(index, 67500.0f, 2500.0f);
        index = situ_push_message_index(229, 0, 0, 22500.0f, 55000.0f);
        situ_push_point(index, 47500.0f, 50000.0f);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (!algo_buff.flag[6] && (maindata.time == FR(10800) || SITU_PLAYER->kills >= 100)) {
#else
    if (!algo_buff.flag[6] && (maindata.time == FR(10800) || maindata.player->kills >= 100)) {
#endif
        algo_buff.flag[6] = 1;
        algo_buff.time = maindata.time;
        leader = &group_info[1][1];
        other = leader + 5;
        group = &group_info[1][0];
        for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!group->hidden && DW2_REL(group->data)->kind != 5) {
#else
            if (!group->hidden && group->data->kind != 5) {
#endif
                if (group->army == leader->army) {
                    situ_change_order(group, -127);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->appear = 3;
#else
                    group->data->appear = 3;
#endif
                } else if (group->army == other->army) {
                    situ_change_order(group, 0x61);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->appear = 3;
#else
                    group->data->appear = 3;
#endif
                }
            }
        }
    }
    if (!algo_buff.flag[7] && algo_buff.flag[6] && maindata.time >= algo_buff.time + FR(18000)) {
        algo_buff.flag[7] = 1;
        situ_push_message(230, 0, 0, 0, 0);
        situ_push_message(231, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[8] && algo_buff.flag[7]) {
        if (!check_dead_for_leader(&group_info[1][4])) {
            if (map_info[3 * 16 + 4].groups[0] || map_info[12 * 16 + 4].groups[0]) {
                algo_buff.flag[8] = 1;
                situ_push_message(232, 0, 0, 0, 0);
                index = situ_push_message_index(273, 0, 0, 67500.0f, 47500.0f);
                situ_push_point(index, 18500.0f, 52500.0f);
                situ_push_message(246, 1, group_info[1][7].army, 0, 0);
                situ_push_message(246, 1, group_info[1][8].army, 0, 0);
                /* FAKEMATCH: the dead index result ends the CSE block before message 234, as in
                   the original (flag 9 reassigns index). */
                index = situ_push_message_index(233, 0, 0, 0, 0);
                situ_push_message(234, 0, 0, 0, 0);
                leader = &group_info[1][1];
                situ_push_message(240, leader->army, 100, 0, 0);
                other = leader + 5;
                situ_push_message(240, other->army, 100, 0, 0);
                group = &group_info[1][0];
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!group->hidden && DW2_REL(group->data)->kind != 5) {
#else
                    if (!group->hidden && group->data->kind != 5) {
#endif
                        if (group->army == leader->army) {
                            situ_change_order(group, -58);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            DW2_REL(group->data)->appear = 0;
#else
                            group->data->appear = 0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            DW2_REL(group->data)->kind = 1;
#else
                            group->data->kind = 1;
#endif
                        } else if (group->army == other->army) {
                            situ_wake(group, 1, 0x1a);
                        }
                    }
                }
            }
        } else {
            algo_buff.flag[8] = 1;
        }
    }
    if (!algo_buff.flag[9]) {
        if (!check_dead_for_leader(&group_info[1][4])) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (SITU_PLAYER->cell_x >= 5 && SITU_PLAYER->cell_x <= 6
                && SITU_PLAYER->cell_y >= 3 && SITU_PLAYER->cell_y < 6) {
                algo_buff.flag[9] = 1;
            } else if (map_info[4 * 16 + 2].groups[0] || map_info[4 * 16 + 5].groups[0]
                       || map_info[5 * 16 + 2].groups[0]
                       || (SITU_PLAYER->cell_x == 4 && SITU_PLAYER->cell_y == 2)
                       || (SITU_PLAYER->cell_x == 5 && SITU_PLAYER->cell_y == 2)
                       || (SITU_PLAYER->cell_x == 4 && SITU_PLAYER->cell_y == 5)) {
#else
            if (maindata.player->cell_x >= 5 && maindata.player->cell_x <= 6
                && maindata.player->cell_y >= 3 && maindata.player->cell_y < 6) {
                algo_buff.flag[9] = 1;
            } else if (map_info[4 * 16 + 2].groups[0] || map_info[4 * 16 + 5].groups[0]
                       || map_info[5 * 16 + 2].groups[0]
                       || (maindata.player->cell_x == 4 && maindata.player->cell_y == 2)
                       || (maindata.player->cell_x == 5 && maindata.player->cell_y == 2)
                       || (maindata.player->cell_x == 4 && maindata.player->cell_y == 5)) {
#endif
                algo_buff.flag[9] = 1;
                situ_push_message(274, 0, 0, 0, 0);
                index = situ_push_message_index(235, 0, 0, 25000.0f, 20000.0f);
                situ_push_point(index, 25000.0f, 25000.0f);
                situ_push_point(index, 25000.0f, 15000.0f);
            }
        } else {
            algo_buff.flag[9] = 1;
        }
    }
    if (!algo_buff.flag[10] && check_dead_for_leader_down(&group_info[1][4])) {
        algo_buff.flag[10] = 1;
        situ_push_message(271, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[11] && algo_buff.flag[12]) {
        algo_buff.flag[11] = 1;
        situ_push_message(258, 1, 0, 0, 0);
    }
}
