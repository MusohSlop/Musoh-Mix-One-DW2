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

static __inline__ void apply_reinforcement_orders(SituGroupInfo *group,
                                                  unsigned char guard,
                                                  unsigned int order,
                                                  unsigned char appear)
{
    situ_change_order(group, order);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->appear = appear;
#else
    group->data->appear = appear;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->guard = guard;
#else
    group->data->guard = guard;
#endif
}

void scenario_iryou_shoku(void)
{
    SituGroupInfo *other;
    SituGroupInfo *group;
    int i, index, found;

    if (!algo_buff.flag[0]) {

        algo_buff.flag[0] = 1;
        group = &group_info[0][2];
        situ_push_message(201, 0, 0, group->x, group->z);
        group = &group_info[1][5];
        situ_push_message(202, 0, 0, group->x, group->z);
        other = &group_info[0][0];
        group = &group_info[0][1];
        for (i = 0; i < 255; i++, other++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (other->army == group->army && DW2_REL(other->data)->kind != 3)
#else
            if (other->army == group->army && other->data->kind != 3)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(other->data)->guard = 5;
#else
                other->data->guard = 5;
#endif
        }
        situ_push_message(203, 0, 0, 50000.0f, 45000.0f);
        group = &group_info[1][2];
        situ_push_message(204, 0, 0, group->x, group->z);
    }
    if (!algo_buff.flag[1]) {

        group = &group_info[0][3];
        if (!check_dead_for_leader(group)) {
            if (check_dead_for_leader_down(group - 1)) {
                situ_push_message(205, 0, 0, 0, 0);
                situ_push_message(239, group->army, 200, 0, 0);
                algo_buff.flag[1] = 1;
            }
        } else {
            algo_buff.flag[1] = 1;
        }
    }
    if (!algo_buff.flag[2]) {

        group = &group_info[0][2];
        if (!check_dead_for_leader(group)) {
            if (check_dead_for_leader_down(group + 1)) {
                situ_push_message(206, 0, 0, 0, 0);
                situ_push_message(239, group->army, 300, 0, 0);
                algo_buff.flag[2] = 1;
            }
        } else {
            algo_buff.flag[2] = 1;
        }
    }
    if (!algo_buff.flag[3]) {
        SituGroupInfo *other;

        group = &group_info[1][1];
        if (!check_dead_for_leader(group) && !check_dead_for_leader(&group_info[0][3])
            && !check_dead_for_leader(&group_info[0][15])) {
            other = &group_info[0][0];
            if ((situ_army(0, other[1].army)->contact >> group_info[1][5].army) & 1) {
                algo_buff.time = maindata.time;
                algo_buff.flag[3] = 1;
                situ_push_message(246, 1, group_info[1][1].army, 0, 0);
                situ_push_message(207, 0, 0, 31500.0f, 73500.0f);
                situ_push_message(208, 0, 0, 0, 0);
                group = other;
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!group->hidden && (i == 15 || DW2_REL(group->data)->parent == 15)) {
#else
                    if (!group->hidden && (i == 15 || group->data->parent == 15)) {
#endif
                        apply_reinforcement_orders(group, 1, 30, 3);
                    }
                }
            }
        } else {
            algo_buff.flag[3] = 1;
        }
    }
    if (!algo_buff.flag[4]) {

        if (algo_buff.flag[3]) {
            group = &group_info[1][2];
            if (!check_dead_for_leader(group)) {
                if (maindata.time >= algo_buff.time + FR(3600)) {
                    algo_buff.flag[4] = 1;
                    situ_push_message(209, 0, 0, 0, 0);
                    situ_push_message(210, 0, 0, 0, 0);
                    situ_push_message(246, 1, group->army, 0, 0);
                }
            } else {
                algo_buff.flag[4] = 1;
            }
        }
    }
    if (!algo_buff.flag[5]) {

        if (algo_buff.flag[4] && !check_dead_for_leader(group = &group_info[1][2]) && !check_dead_for_leader(&group_info[0][3])) {
            found = 0;
            group = &group_info[1][125];
            for (i = 125; i < 128; i++, group++) {
                if (!group->hidden && group->alert) {
                    found = 1;
                    break;
                }
            }
            group = &group_info[1][2];
            if (DW2_PS2_OFF_FIELD(group, group->unit) && found) {
                algo_buff.flag[5] = 1;
                situ_push_message(211, 0, 0, 0, 0);
                maindata.retreat = 1;
                index = situ_push_message_index(271, 0, 0, 20000.0f, 30000.0f);
                situ_push_point(index, 20000.0f, 15000.0f);
                situ_push_point(index, 35000.0f, 30000.0f);
                situ_push_point(index, 35000.0f, 15000.0f);
                situ_push_message(243, 54, 98, 0, 0);
                group = &group_info[0][3];
                situ_push_message(212, 0, 0, group->x, group->z);
                situ_push_message(239, group->army, -200, 0, 0);
                situ_push_message(241, 0, -100, 0, 0);
                other = &group_info[1][2];
                situ_push_message(213, 0, 0, other->x, other->z);
                situ_push_message(214, 0, 0, 0, 0);
                group = &group_info[1][0];
                for (i = 0; i < 255; i++, group++) {
                    if (!group->hidden && group->army == other->army) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->guard = 3;
#else
                        group->data->guard = 3;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->kind = 1;
#else
                        group->data->kind = 1;
#endif
                    }
                }
                group = &group_info[0][0];
                for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if (!group->hidden && (i == 15 || DW2_REL(group->data)->parent == 15)) {
#else
                    if (!group->hidden && (i == 15 || group->data->parent == 15)) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->appear = 0;
#else
                        group->data->appear = 0;
#endif
                        group->alert = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                        DW2_REL(group->data)->guard = 2;
#else
                        group->data->guard = 2;
#endif
                    }
                }
            }
        }
    }
    if (!algo_buff.flag[6]) {

        group = &group_info[1][2];
        if (!check_dead_for_leader(group)) {
            if (group->map_x == 4 && group->map_y == 8) {
                algo_buff.flag[6] = 1;
                situ_push_message(274, 1, 2, 15000.0f, 50000.0f);
                situ_push_message(215, 0, 0, 0, 0);
            }
        } else {
            algo_buff.flag[6] = 1;
        }
    }
    if (!algo_buff.flag[7] && algo_buff.flag[6]) {

        group = &group_info[0][0];

        if (field_wall_data[1][17] & 0x10 && field_wall_data[3][31] & 0x10) {
            if (group->map_x == 2 && group->map_y == 13) {
                other = &group_info[1][0];
                group = other;
                for (i = 0; i < 255; i++, group++) {
                    if (!group->hidden && group->army == other->army && group->map_x == 2 && group->map_y == 13) {
                        algo_buff.flag[7] = 1;
                        situ_push_message(273, 0, 0, 75000.0f, 57500.0f);
                        situ_push_message(247, 0, group_info[0][0].army, 0, 0);
                        situ_push_message(216, 0, 0, 0, 0);
                        break;
                    }
                }
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8] && algo_buff.flag[9]) {
        algo_buff.flag[8] = 1;
        situ_push_message(257, 1, 0, 0, 0);
    }
}
