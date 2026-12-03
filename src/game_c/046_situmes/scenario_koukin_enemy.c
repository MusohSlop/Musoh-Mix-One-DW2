#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"

void scenario_koukin_enemy(void)
{
    SituGroupInfo *group, *leader;
    int i;

    if (!algo_buff.flag[5]) {
        group = group_info[0];
        algo_buff.flag[5] = 1;
        situ_push_message(61, 0, 0, group->x, group->z);
        if (maindata.map == 27) {
            group = group_info[1];
            for (i = 0; i < 255; i++, group++) {
                if (!group->hidden)
                    group->alert = 1;
            }
        }
    }
    if (!algo_buff.flag[6] && check_dead_for_leader_down(&group_info[0][7])) {
        algo_buff.flag[6] = 1;
        group = group_info[0];
        leader = &group_info[0][5];
        for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (group->army == leader->army && (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7))
#else
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(group->data)->kind = 1;
#else
                group->data->kind = 1;
#endif
        }
    }
    if (!algo_buff.flag[7] && check_dead_for_leader_down(&group_info[0][6])) {
        algo_buff.flag[7] = 1;
        group = group_info[0];
        leader = &group_info[0][11];
        for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (group->army == leader->army && (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7))
#else
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(group->data)->kind = 1;
#else
                group->data->kind = 1;
#endif
        }
    }
    if (!algo_buff.flag[8] && check_dead_for_leader_down(&group_info[0][10])) {
        algo_buff.flag[8] = 1;
        group = group_info[0];
        leader = &group_info[0][4];
        for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (group->army == leader->army && (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7))
#else
            if (group->army == leader->army && (group->data->kind == 2 || group->data->kind == 7))
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                DW2_REL(group->data)->kind = 1;
#else
                group->data->kind = 1;
#endif
        }
    }
    if (!algo_buff.flag[9]) {
        if ((check_dead_for_leader_down(&group_info[0][5]) && check_dead_for_leader_down(&group_info[0][11])
             && check_dead_for_leader_down(&group_info[0][4]))
            || check_dead_for_leader_down(&group_info[0][3])) {
                group = group_info[1];
            situ_push_message(62, 0, 0, group->x, group->z);
            algo_buff.flag[9] = 1;
            group = group_info[0];
            for (i = 0; i < 255; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (DW2_REL(group->data)->kind == 2 || DW2_REL(group->data)->kind == 7) {
#else
                if (group->data->kind == 2 || group->data->kind == 7) {
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->kind = 1;
#else
                    group->data->kind = 1;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    DW2_REL(group->data)->guard = 0;
#else
                    group->data->guard = 0;
#endif
                }
            }
        }
    }
}
