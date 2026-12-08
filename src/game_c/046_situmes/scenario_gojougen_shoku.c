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

void scenario_gojougen_shoku(void)
{
    SituGroupInfo *group, *target;
    int i, index;

    if (!algo_buff.flag[5]) {
        SituGroupInfo *other;

        algo_buff.flag[5] = 1;
        situ_push_message(217, 0, 0, 0, 0);
        group = &group_info[0][1];
        index = situ_push_message_index(218, 0, 0, group->x, group->z);
        group = &group_info[0][5];
        situ_push_point(index, group->x, group->z);
        group++;
        situ_push_point(index, group->x, group->z);
        group -= 4;
        index = situ_push_message_index(219, 0, 0, group->x, group->z);
        group = &group_info[0][3];
        situ_push_point(index, group->x, group->z);
    }
    if (!algo_buff.flag[6]) {
        SituGroupInfo *leader;

        if (!algo_buff.flag[8] && maindata.map != 2
            && !check_dead_for_leader(leader = &group_info[1][1])
            && !check_dead_for_leader(target = &group_info[0][3]) && !check_dead_for_leader(&group_info[0][4])) {
            if (!map_info[154].groups[1]) {
                algo_buff.flag[6] = 1;
                situ_push_message(220, 0, 0, 0, 0);
                situ_push_message(221, 0, 0, 0, 0);
                situ_push_message(222, 0, 0, 0, 0);
                group = &group_info[0][0];
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!group->hidden && group->army == target->army && DW2_REL(group->data)->kind == 2)
#else
                    if (!group->hidden && group->army == target->army && group->data->kind == 2)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->kind = 1;
#else
                        group->data->kind = 1;
#endif
                }
            }
        } else {
            algo_buff.flag[6] = 1;
        }
    }
    if (!algo_buff.flag[8]) {
        target = &group_info[0][2];
        if (check_dead_for_leader(target)
            || (check_dead_for_leader(target - 1) && check_dead_for_leader(target + 3))) {
            group = group_info[1];
            target = &group_info[1][1];
            algo_buff.flag[8] = 1;
            for (i = 0; i < 255; i++, group++) {
                if (!group->hidden && group->army == target->army
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    && (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7))
#else
                    && (group->data->kind == 2 || group->data->kind == 7))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->kind = 1;
#else
                    group->data->kind = 1;
#endif
            }
        }
    }
    if (!algo_buff.flag[7]) {
        group = &group_info[0][3];
        target = &group_info[1][1];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(target)) {
            if (group->map_x == 10 && group->map_y == 11) {
                algo_buff.flag[7] = 1;
                situ_push_message(246, 1, target->army, 0, 0);
                situ_push_message(223, 0, 0, 47500.0f, 52500.0f);
                situ_push_message(240, target->army, 100, 0, 0);
                group = &group_info[1][0];
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (group->army == target->army && (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7))
#else
                    if (group->army == target->army && (group->data->kind == 2 || group->data->kind == 7))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->kind = 1;
#else
                        group->data->kind = 1;
#endif
                }
                situ_push_message(224, 0, 0, 0, 0);
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[9]) {
        if (algo_buff.flag[7]) {
            group = &group_info[0][3];
            if (!check_dead_for_leader(group) && maindata.map != 14) {
                if (maindata.army[0][group->army].state != 2) {
                    algo_buff.flag[9] = 1;
                    situ_push_message(225, maindata.map, 0, group->x, group->z);
                }
            } else {
                algo_buff.flag[9] = 1;
            }
        }
    }
    if (!algo_buff.flag[11]) {
        group = &group_info[0][2];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(group + 2)
            && !check_dead_for_leader(&group_info[1][5])) {
            if (!(field_wall_data[1][21] & 0x20)) {
                algo_buff.time = maindata.time;
                algo_buff.flag[11] = 1;
                situ_push_message(226, 0, 0, group->x, group->z);
                target = group;
                group = group_info[0];
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!group->hidden && group->army == target->army && DW2_REL(group->data)->kind == 2)
#else
                    if (!group->hidden && group->army == target->army && group->data->kind == 2)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->kind = 1;
#else
                        group->data->kind = 1;
#endif
                }
            }
        } else {
            algo_buff.flag[11] = 1;
            algo_buff.flag[15] = 1;
        }
    }
    if (!algo_buff.flag[12] && check_dead_for_leader_down(&group_info[0][4])) {
        algo_buff.flag[12] = 1;
        situ_push_message(271, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[13]) {
        if (!check_dead_for_leader(&group_info[1][6])) {
            if (map_info[124].groups[0]
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                || (SITU_PLAYER->cell_x == 7 && SITU_PLAYER->cell_y == 12)) {
#else
                || (maindata.player->cell_x == 7 && maindata.player->cell_y == 12)) {
#endif
                algo_buff.flag[13] = 1;
                situ_push_message(272, 0, 0, 37500.0f, 60000.0f);
            }
        } else {
            algo_buff.flag[13] = 1;
            algo_buff.flag[14] = 1;
        }
    }
    if (algo_buff.flag[13] && !algo_buff.flag[14] && !(maindata.time & 1)) {
        int waiting_group;

        group = group_info[0];
        for (waiting_group = 0; waiting_group < 255; waiting_group++, group++) {
            if (!group->hidden && DW2_PS2_OFF_FIELD(group, group->unit) && group->map_x == 7 && group->map_y == 12)
                group->wait--;
        }
    }
    if (!algo_buff.flag[14] && check_dead_for_leader(&group_info[1][6])) {
        algo_buff.flag[14] = 1;
        situ_push_message(259, 0, 6, 0, 0);
        situ_push_message(259, 0, 7, 0, 0);
    }
    if (!algo_buff.flag[15]) {
        if (maindata.map != 26 && !check_dead_for_leader(&group_info[0][4])) {
            if (algo_buff.flag[11] && maindata.time >= algo_buff.time + FR(1800)) {
                algo_buff.flag[15] = 1;
                index = situ_push_message_index(227, 0, 0, 67500.0f, 47500.0f);
                situ_push_point(index, 18500.0f, 52500.0f);
                index = situ_push_message_index(273, 0, 0, 67500.0f, 47500.0f);
                situ_push_point(index, 18500.0f, 52500.0f);
                situ_push_message(246, 0, group_info[0][7].army, 0, 0);
                situ_push_message(246, 0, group_info[0][8].army, 0, 0);
            }
        } else {
            algo_buff.flag[15] = 1;
        }
    }
    if (!algo_buff.flag[16] && algo_buff.flag[17]) {
        algo_buff.flag[16] = 1;
        situ_push_message(258, 1, 0, 0, 0);
    }
}
