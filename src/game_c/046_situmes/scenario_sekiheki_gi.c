#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "region.h"
#if DW2_PAL /* 50 Hz: 5 min */
#define SEKIHEKI_GI_TIME 15000
#else
#define SEKIHEKI_GI_TIME 18000
#endif

void scenario_sekiheki_gi(void)
{
    SituGroupInfo *group, *other, *leader;
    int index, name;

    if (!algo_buff.flag[0]) {
        algo_buff.flag[0] = 1;
        situ_push_message(153, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[1] && maindata.time >= SEKIHEKI_GI_TIME) {
        algo_buff.flag[1] = 1;
        situ_push_message(271, 0, 0, 0, 0);
        group = &group_info[1][2];
        situ_push_message(247, 1, group->army, 0, 0);
        situ_push_message(154, 0, 0, group->x, group->z);
        group = &group_info[0][10];
        other = group + 1;
        index = situ_push_message_index(155, 0, 0, group->x, group->z);
        situ_push_point(index, other->x, other->z);
        situ_push_message(252, group->army, 2, 0, 0);
        situ_push_message(252, other->army, 2, 0, 0);
        situ_change_order(group_info[1] + 7, -86);
    }
    if (!algo_buff.flag[2]) {
      leader = &group_info[1][7];
      if (check_dead_for_leader(leader)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL((leader + -7)->data)->name;
#else
        name = (leader + -7)->data->name;
#endif
        situ_push_message(SITU_GI_DEAD_MES, name, 0, 0, 0);
        algo_buff.flag[2] = 1;
        algo_buff.flag[3] = 1;
        if (!algo_buff.flag[1]) {
            algo_buff.flag[1] = 1;
            algo_buff.flag[4] = 1;
        }
        if (!algo_buff.flag[3]) {
            algo_buff.flag[3] = 1;
            algo_buff.flag[4] = 1;
        }
      }
    }
    if (!algo_buff.flag[3] && algo_buff.flag[1]) {
      group = &group_info[1][7];
      if (!check_dead_for_leader(group - 6) && group->map_x == 10 && group->map_y == 10) {
        algo_buff.flag[2] = 1;
        algo_buff.flag[3] = 1;
#if DW2_REGION >= DW2_REGION_US
        algo_buff.flag[6] = 1;
#endif
        situ_push_message(157, 0, 0, 0, 0);
        situ_push_message(158, 0, 0, 0, 0);
        maindata.result = 1;
        situ_push_message(272, 0, 0, 0, 0);
        situ_push_message(242, 0, 0, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        name = DW2_REL((group_info[0] + 0)->data)->name;
#else
        name = (group_info[0] + 0)->data->name;
#endif
        situ_push_message(159, name, 0, 0, 0);
        situ_push_message(241, 0, -200, 0, 0);
        situ_push_message(241, 1, 200, 0, 0);
        group = &group_info[0][0];
        situ_change_order(group, 93);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        DW2_REL(group->data)->appear = 3;
#else
        group->data->appear = 3;
#endif
        algo_buff.time = maindata.time;
      }
    }
    if (!algo_buff.flag[4] && algo_buff.flag[3]) {
        switch (maindata.map) {
        case 11:
            group = &group_info[0][0];
            /* FAKEMATCH: the original leaves loop notes here (a compiled-out macro): the next label gets the
               8-byte loop alignment (+0x8bc nop) and the flag[3] branch fills its slot from that target (beql). */
            do {} while (0);
            break;
        }
    }
    if (!algo_buff.flag[5] && algo_buff.flag[SITU_GI_POWER_FLAG]) {
        algo_buff.flag[5] = 1;
        situ_push_message(255, 1, 0, 0, 0);
    }
}
