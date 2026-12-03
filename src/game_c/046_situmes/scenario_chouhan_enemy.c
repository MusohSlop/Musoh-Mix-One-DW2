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

void scenario_chouhan_enemy(void)
{
    SituGroupInfo *group, *second, *third;
    SituArmy *army;
    int i, count, morale, index;

    if (!algo_buff.flag[0]) {
        algo_buff.flag[0] = 1;
        situ_push_message(122, maindata.map, 0, 0, 0);
    }
    if (!algo_buff.flag[1]) {
        group = &group_info[1][1];
        if (situ_army(1, group->army)->contact) {
            algo_buff.flag[1] = 1;
            situ_push_message(123, 0, 0, group->x, group->z);
            morale = maindata.army[0][group_info[0][3].army].flag + 200;
            if (maindata.army[1][group->army].flag < morale)
                change_to_army_morale(1, group->army, morale);
            situ_push_message(254, 1, 1, 0, 0);
        }
    }
    if (!algo_buff.flag[2]) {
        group = &group_info[1][2];
        if (situ_army(1, group->army)->contact) {
            algo_buff.flag[2] = 1;
            situ_push_message(124, 0, 0, group->x, group->z);
            morale = maindata.army[0][group_info[0][11].army].flag + 200;
            if (maindata.army[1][group->army].flag < morale)
                change_to_army_morale(1, group->army, morale);
            situ_push_message(254, 1, 2, 0, 0);
        }
    }
    if (!algo_buff.flag[3]) {
        group = &group_info[1][3];
        if (situ_army(1, group->army)->contact) {
            algo_buff.flag[3] = 1;
            situ_push_message(125, 0, 0, group->x, group->z);
            morale = maindata.army[0][group_info[0][2].army].flag + 200;
            if (maindata.army[1][group->army].flag < morale)
                change_to_army_morale(1, group->army, morale);
            situ_push_message(254, 1, 3, 0, 0);
        }
    }
    if (!algo_buff.flag[4]) {
        group = &group_info[1][1];
        second = group + 1;
        third = group + 2;
        if (maindata.map != 11 && !check_dead_for_leader(group) && !check_dead_for_leader(second)
            && !check_dead_for_leader(third)) {
            count = 0;
            army = maindata.army[0];
            for (i = 0; i < 12; i++, army++) {
                if (army->leader < 255 && !army->inactive
                    && (army->engaged & (1 << group->army | 1 << second->army | 1 << third->army))
                    && army->state != 2)
                    count++;
            }
            if (count >= 2) {
                algo_buff.flag[4] = 1;
                group = &group_info[0][0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (DW2_REL(group->data)->appear == 2) {
#else
                if (group->data->appear == 2) {
#endif
                    situ_push_message(126, maindata.map, 0, 0, 0);
                } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    situ_push_message(126, DW2_REL(group->data)->name, 0, 0, 0);
#else
                    situ_push_message(126, group->data->name, 0, 0, 0);
#endif
                    situ_push_message(127, maindata.map, 0, 0, 0);
                }
            }
        } else {
            algo_buff.flag[4] = 1;
        }
    }
    if (!algo_buff.flag[5]) {
        group = &group_info[1][0];
        if ((group->map_x == 12 && group->map_y == 6) || check_dead_for_leader_down(&group_info[0][2])
            || check_dead_for_leader_down(&group_info[0][3]) || maindata.time >= FR(36000)) {
            algo_buff.flag[5] = 1;
            situ_push_message(128, 0, 0, 0, 0);
            index = situ_push_message_index(272, 0, 0, 37500.0f, 75000.0f);
            situ_push_point(index, 17500.0f, 75000.0f);
            situ_push_point(index, 5000.0f, 52500.0f);
            situ_push_point(index, 7500.0f, 5000.0f);
            situ_push_point(index, 22500.0f, 5000.0f);
            situ_push_point(index, 7500.0f, 20000.0f);
            situ_push_message(247, 0, group_info[0][1].army, 0, 0);
            situ_push_message(247, 0, group_info[0][4].army, 0, 0);
            situ_push_message(247, 0, group_info[0][5].army, 0, 0);
            situ_push_message(247, 0, group_info[0][7].army, 0, 0);
            situ_push_message(129, 0, 0, 0, 0);
            group = &group_info[1][0];
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (!group->hidden && DW2_REL(group->data)->kind != 5) {
#else
                if (!group->hidden && group->data->kind != 5) {
#endif
                    if (i == 3) {
                        situ_change_order(group, -59);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->kind = 7;
#else
                        group->data->kind = 7;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        if (DW2_REL(group->data)->state == 6)
#else
                        if (group->data->state == 6)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                            DW2_REL(group->data)->state = 5;
#else
                            group->data->state = 5;
#endif
                    } else {
                        situ_change_order(group, -4);
                    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->appear = 3;
#else
                    group->data->appear = 3;
#endif
                }
            }
            situ_push_message(130, 0, 0, 0, 0);
        }
    }
    if (!algo_buff.flag[6]) {
        group = &group_info[1][0];
        if (group->map_x == 12 && group->map_y == 5)
            algo_buff.flag[6] = 1;
    }
    if (!algo_buff.flag[7] && algo_buff.flag[6]) {
        group = &group_info[1][3];
        if (group->map_x == 12 && group->map_y == 5 && map_info[12 * 16 + 4].groups[0] > 0
            && check_leader_ride_horse(group)) {
            maindata.escape = 1;
            situ_push_message(271, 0, 0, 62500.0f, 27500.0f);
            situ_push_message(238, group->army, 850, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_REL(group->data)->kind = 7;
#else
            group->data->kind = 7;
#endif
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8]) {
        group = &group_info[1][0];
        if (group->map_x == 15 && group->map_y == 12) {
            situ_push_message(131, 0, 0, 0, 0);
            situ_push_message(132, 0, 0, 0, 0);
            situ_push_message(275, 0, 0, 77500.0f, 62500.0f);
            situ_push_message(264, 0, 0, 0, 0);
            algo_buff.stop = 1;
        }
    }
    if (algo_buff.flag[5] && !algo_buff.flag[8]) {
        group = &group_info[1][1];
        for (i = 0; i < 254; i++, group++) {
            if (!group->hidden && group->map_x == 15 && group->map_y == 12)
                scenario_kill_group_one(group);
        }
    }
    if (!algo_buff.flag[9] && algo_buff.flag[10]) {
        algo_buff.flag[9] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
