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

void scenario_kanto_allies(void)
{
    SituGroupInfo *group, *other, *target;
    float dx, dz, ex, ez;
    int i, j, found;

    if (!algo_buff.flag[3]) {
        other = &group_info[0][15];
        algo_buff.flag[3] = 1;
        situ_push_message(85, 0, 0, other->x, other->z);
        other -= 14;
        situ_push_message(86, 0, 0, other->x, other->z);
        other++;
        situ_push_message(87, 0, 0, other->x, other->z);
    }
    if (!algo_buff.flag[4]) {
        other = &group_info[1][2];
        if (maindata.time == FR(18000) || maindata.army[1][other->army].contact) {
            algo_buff.flag[4] = 1;
            if (!check_dead_for_leader(other)) {
                situ_push_message(88, 0, 0, other->x, other->z);
                group = other - 2;
                for (i = 0; i < 255; i++, group++) {
                    if (other->army == group->army)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->hold = 0;
#else
                        group->data->hold = 0;
#endif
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
            dx = (group - 1)->x;
            situ_push_message(89, 0, 0, dx, other->z);
            group = other;
            for (i = 0; i < 255; i++, group++) {
                if (other->army == group->army)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->hold = 0;
#else
                    group->data->hold = 0;
#endif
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
                if (maindata.time >= algo_buff.time + FR(7200) && found) {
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
        other = &group_info[1][6];
        if (!check_dead_for_leader(other)) {
            if (check_dead_for_leader_down(other - 5) && check_dead_for_leader_down(other - 4)) {
                situ_push_message(90, 0, 0, other->x, other->z);
                algo_buff.flag[7] = 1;
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8]) {
        other = &group_info[1][6];
        if (check_dead_for_leader(other) && DW2_PS2_OFF_FIELD(&group_info[1][0], group_info[1][0].unit)) {
            algo_buff.flag[8] = 1;
            situ_push_message(271, 0, 0, 42500.0f, 52500.0f);
            situ_push_message(241, 1, -300, 0, 0);
            other -= 6;
            situ_push_message(93, 0, 0, group_info[1][0].x, other->z);
            situ_push_message(94, 0, 0, group_info[1][0].x, other->z);
            other = &group_info[0][0];
            for (i = 0; i < 255; i++, other++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (!other->hidden && DW2_REL(other->data)->rank != 2 && DW2_REL(other->data)->rank != 3) {
#else
                if (!other->hidden && other->data->rank != 2 && other->data->rank != 3) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(other->data)->kind = 1;
#else
                    other->data->kind = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(other->data)->guard = 0;
#else
                    other->data->guard = 0;
#endif
                }
            }
        }
    }
    if (!algo_buff.flag[9]) {
        other = group_info[0];
        group = &group_info[1][12];
        target = &group_info[1][13];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(target)
            && !check_dead_for_leader(other + 18)) {
            for (i = 0; i < 255; i++, other++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (!other->hidden && DW2_REL(other->data)->parent == 18) {
#else
                if (!other->hidden && other->data->parent == 18) {
#endif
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
        SituGroupInfo *member;
        other = &group_info[1][12];
        member = other - 12;
        army = other->army;
        for (i = 0; i < 255; i++, member++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (!member->hidden && member->army == army && DW2_REL(member->data)->cell)
#else
            if (!member->hidden && member->army == army && member->data->cell)
#endif
                member->mode = 4;
        }
    }
    if (!algo_buff.flag[11] && !algo_buff.flag[12]) {
        if (algo_buff.flag[6]) {
            group = &group_info[1][6];
            if (check_dead_for_leader(group)) {
                algo_buff.flag[11] = 1;
                algo_buff.flag[12] = 1;
                algo_buff.flag[13] = 1;
            } else {
                other = group - 6;
                if (maindata.time >= algo_buff.time + FR(3600)) {
                    if (!(rand() & 1)) {
                        situ_push_message(272, 0, 0, 49200.0f, 14500.0f);
                        situ_push_message(259, 1, 21, 0, 0);
                        situ_push_message(95, 0, 0, 49200.0f, 14500.0f);
                        situ_push_message(247, 1, other->army, 0, 0);
                        algo_buff.flag[11] = 1;
#if DW2_REGION >= DW2_REGION_US
                        algo_buff.flag[16] = 1;
#endif
                    } else {
                        situ_push_message(274, 0, 0, 50500.0f, 17500.0f);
                        situ_push_message(96, 0, 0, 50500.0f, 17500.0f);
                        situ_push_message(246, 1, other->army, 0, 0);
                        algo_buff.flag[12] = 1;
                    }
                }
            }
        }
    }
#if DW2_REGION >= DW2_REGION_US
    if (algo_buff.flag[16] && !(maindata.time & 1)) {
#else
    if (algo_buff.flag[11] && !algo_buff.flag[13] && !(maindata.time & 1)) {
#endif
        other = &group_info[0][0];
        for (j = 0; j < 255; j++, other++) {
            if (!other->hidden && DW2_PS2_OFF_FIELD(other, other->unit) && other->map_x == 11 && other->map_y == 3)
                other->wait--;
        }
    }
    if (!algo_buff.flag[13] && algo_buff.flag[11] && !algo_buff.flag[12]
        && check_dead_for_leader(&group_info[1][141])) {
        algo_buff.flag[13] = 1;
        situ_push_message(259, 0, 21, 0, 0);
    }
    if (!algo_buff.flag[14]) {
        SituGroupInfo *leader;

        group = &group_info[1][1];
        if (check_dead_for_leader_down(group)) {
            target = &group_info[0][18];
            other = &group_info[0][0];
            leader = &group_info[0][3];
            group = &group_info[0][5];
            for (j = 0; j < 255; j++, other++) {
                if (!other->hidden && (other->army == leader->army || other->army == group->army
                                       || other->army == target->army))
                    other->alert = 1;
            }
        }
    }
    if (!algo_buff.flag[15] && algo_buff.flag[SITU_KANTO_POWER_FLAG]) {
        algo_buff.flag[15] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
