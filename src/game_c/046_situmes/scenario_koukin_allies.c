#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: the events go by where the PS2 would have each group (DW2_PS2_OFF_FIELD) */

void scenario_koukin_allies(void)
{
    SituGroupInfo *group, *enemy;
    float x, z;
    int i, j, found;

    if (!algo_buff.flag[5]) {
        algo_buff.flag[5] = 1;
        group = &group_info[0][0];
        situ_push_message(59, 0, 0, group->x, group->z);
    }
    if (!algo_buff.flag[6]) {
        group = &group_info[1][0];
        found = 0;
        for (i = 0; i < 12; i++, group++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            x = group->x - SITU_PLAYER->position.axis[0];
            z = group->z - SITU_PLAYER->position.axis[2];
#else
            x = group->x - maindata.player->position.axis[0];
            z = group->z - maindata.player->position.axis[2];
#endif
            if (x * x + z * z < 4000000.0f) {
                found = 1;
                break;
            }
        }
        if (found) {
            algo_buff.flag[6] = 1;
            switch (char_homeland[maindata.map]) {
            case 0:
                x = 29800.0f;
                z = 47500.0f;
                group = &group_info[0][1];
                break;
            case 1:
                x = 29800.0f;
                z = 27500.0f;
                group = &group_info[0][6];
                break;
            case 2:
                x = 42500.0f;
                z = 19800.0f;
                group = &group_info[0][10];
                break;
            default:
                x = 29800.0f;
                z = 47500.0f;
                group = &group_info[0][0];
                break;
            }
            if (!check_dead_for_leader_down(group))
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                situ_push_message(60, DW2_REL(group->data)->name, 0, x, z);
#else
                situ_push_message(60, group->data->name, 0, x, z);
#endif
        }
    }
    if (!algo_buff.flag[7]) {
        if (!check_dead_for_leader(&group_info[1][1])) {
            group = &group_info[0][0];
            found = 0;
            for (i = 0; i < 255; i++, group++) {
                if (group->x >= 50000.0f && group->x <= 55000.0f
                    && group->z >= 55000.0f && group->z <= 56000.0f) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                algo_buff.flag[7] = 1;
                algo_buff.flag[8] = 1;
                situ_push_message(271, 0, 0, 52000.0f, 59800.0f);
                situ_push_message(261, 1, 0, 0, 0);
                group = &group_info[0][1];
                enemy = &group_info[1][1];
                situ_push_message(246, 1, enemy->army, 0, 0);
                maindata.army[1][enemy->army].flag = maindata.army[0][group->army].flag + 200;
            } else if (map_info[10 * 16 + 11].groups[0] > 0) {
                algo_buff.flag[7] = 1;
            }
        } else {
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[9] && algo_buff.flag[8] && check_dead_for_leader_down(&group_info[1][1])) {
        algo_buff.flag[9] = 1;
        situ_push_message(281, 0, 0, 52000.0f, 59800.0f);
        situ_push_message(261, 0, 0, 0, 0);
    }
    if (!algo_buff.flag[10]) {
        if (!check_dead_for_leader(&group_info[1][2])) {
            group = &group_info[0][0];
            found = 0;
            for (i = 0; i < 255; i++, group++) {
                if (group->x >= 65000.0f && group->x <= 66000.0f
                    && group->z >= 55000.0f && group->z <= 60000.0f) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                algo_buff.flag[10] = 1;
                algo_buff.flag[11] = 1;
                situ_push_message(272, 0, 0, 68750.0f, 57533.0f);
                group = &group_info[0][6];
                maindata.army[1][group_info[1][2].army].flag = maindata.army[0][group->army].flag + 200;
            }
        } else {
            algo_buff.flag[10] = 1;
            algo_buff.flag[12] = 1;
        }
    }
    if (algo_buff.flag[11] && !algo_buff.flag[12] && !(maindata.time & 1)) {
        group = &group_info[0][0];
        for (j = 0; j < 255; j++, group++) {
            if (!group->hidden && DW2_PS2_OFF_FIELD(group, group->unit) && group->map_x == 13 && group->map_y == 11)
                group->wait--;
        }
    }
    if (!algo_buff.flag[12] && algo_buff.flag[11] && check_dead_for_leader(&group_info[1][2])) {
        algo_buff.flag[12] = 1;
        situ_push_message(259, 0, 6, 0, 0);
    }
    if (!algo_buff.flag[13]) {
        group = &group_info[0][0];
        found = 0;
        for (i = 0; i < 255; i++, group++) {
            if (!group->hidden) {
                x = group->x - 71000.0f;
                z = group->z - 71000.0f;
                if (x * x + z * z < 25000000.0f)
                    found = 1;
            }
        }
        if (found) {
            algo_buff.flag[13] = 1;
            situ_push_message(273, 0, 0, 72550.0f, 72750.0f);
        }
    }
}
