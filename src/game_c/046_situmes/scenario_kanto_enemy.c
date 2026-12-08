#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: the events go by where the PS2 would have each group (DW2_PS2_OFF_FIELD) */

void scenario_kanto_enemy(void)
{
    SituGroupInfo *other, *leader, *unit;
    float dx, dz;
    int i;

    if (!algo_buff.flag[3]) {
        algo_buff.flag[3] = 1;
        situ_push_message(98, 0, 0, 0, 0);
        situ_push_message(99, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[4]) {
        leader = &group_info[0][1];

        if (maindata.army[0][leader->army].state != 2) {
            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
            situ_push_message(100, 0, 0, leader->x, leader->z);
            situ_push_message(101, 0, 0, 0, 0);
            leader++;
            other = leader - 2;
            for (i = 0; i < 255; i++, other++) {
                if (leader->army == other->army)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(other->data)->hold = 0;
#else
                    other->data->hold = 0;
#endif
            }
        }
    }
    if (!algo_buff.flag[5]) {
        SituGroupInfo *group = &group_info[0][1];

        if (check_dead_for_leader_down(group)) {
            algo_buff.flag[4] = 1;
            algo_buff.flag[5] = 1;
            situ_push_message(100, 0, 0, 0, 0);
            situ_push_message(102, 0, 0, 0, 0);
            leader = group + 1;
            other = group - 1;
            for (i = 0; i < 255; i++, other++) {
                if (leader->army == other->army)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(other->data)->hold = 0;
#else
                    other->data->hold = 0;
#endif
            }
        }
    }
    if (!algo_buff.flag[6]) {
        other = &group_info[1][18];
        if (!check_dead_for_leader(other) && !check_dead_for_leader(&group_info[0][12])
            && !check_dead_for_leader(&group_info[0][13])) {
            unit = &group_info[0][0];

            for (i = 0; i < 255; i++, unit++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (!unit->hidden && (DW2_REL(unit->data)->parent == 12 || DW2_REL(unit->data)->parent == 13)) {
#else
                if (!unit->hidden && (unit->data->parent == 12 || unit->data->parent == 13)) {
#endif
                    dx = other->x - unit->x;
                    dz = other->z - unit->z;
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
        int army, j;
        SituGroupInfo *group;
        unit = &group_info[1][18];
        army = unit->army;
        group = unit - 18;

        for (j = 0; j < 255; j++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!group->hidden && group->army == army && DW2_REL(group->data)->cell)
#else
            if (!group->hidden && group->army == army && group->data->cell)
#endif
                group->mode = 4;
        }
    }
    if (!algo_buff.flag[8]) {
        SituGroupInfo *group;

        if (maindata.map != 18) {
            group = &group_info[0][2];
            if (maindata.army[0][group->army].contact) {
                algo_buff.flag[8] = 1;
                situ_push_message(105, 0, 0, 0, 0);
                situ_push_message(106, 0, 0, 0, 0);
                leader = group - 2;
                other = leader;
                for (i = 0; i < 255; i++, other++) {
                    if (leader->army == other->army)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(other->data)->hold = 0;
#else
                        other->data->hold = 0;
#endif
                }
            }
        } else {
            algo_buff.flag[8] = 1;
        }
    }
    if (!algo_buff.flag[9]) {
        SituGroupInfo *group;

        if (maindata.map != 18 && !check_dead_for_leader(group = &group_info[0][6])) {
            leader = group - 6;

            if (DW2_PS2_OFF_FIELD(leader, leader->unit)) {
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
        } else {
            algo_buff.flag[9] = 1;
        }
    }
    if (!algo_buff.flag[10]) {
        SituGroupInfo *group = &group_info[0][6];

        if (check_dead_for_leader_down(group) && DW2_PS2_OFF_FIELD(&group[-6], group[-6].unit)) {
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
            algo_buff.flag[10] = 1;
            algo_buff.flag[11] = 1;
            situ_push_message(107, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(271, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(246, 1, group_info[1][12].army, 0, 0);
            unit = &group_info[0][6];
            situ_push_message(245, 0, unit->army, 0, 0);
            situ_push_message(108, 0, 0, unit->x, unit->z);
            situ_push_message(241, 0, -300, 0, 0);
        }
    }
    if (!algo_buff.flag[12] && (algo_buff.flag[10] || algo_buff.flag[11])) {
        algo_buff.flag[12] = 1;
        unit = group_info[0];
        situ_push_message(109, 0, 0, unit->x, unit->z);
        situ_push_message(110, 0, 0, unit->x, unit->z);
        unit = &group_info[1][0];
        for (i = 0; i < 255; i++, unit++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!unit->hidden && DW2_REL(unit->data)->kind != 4 && DW2_REL(unit->data)->kind != 5) {
#else
            if (!unit->hidden && unit->data->kind != 4 && unit->data->kind != 5) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(unit->data)->kind = 1;
#else
                unit->data->kind = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(unit->data)->guard = 0;
#else
                unit->data->guard = 0;
#endif
            }
        }
    }
    if (!algo_buff.flag[13] && algo_buff.flag[12]) {
        algo_buff.flag[13] = 1;
        unit = &group_info[0][200];
        situ_push_message(249, 0, unit->army, 0, 0);
        situ_push_message(111, 0, 0, unit->x, unit->z);
    }
    if (!algo_buff.flag[14] && algo_buff.flag[15]) {
        algo_buff.flag[14] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
