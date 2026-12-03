#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"

/* situ_push_message with the point count passed in, so the group loop keeps its own 1. */
static __inline__ void PushMessage(int id, int kind, int timer, int points, float x, float z)
{
    if (situation_data.count < 32) {
        situation_data.id[situation_data.count] = id;
        situation_data.kind[situation_data.count] = kind;
        situation_data.timer[situation_data.count] = timer;
        situation_data.points = points;
        situation_data.point[situation_data.count][0].x = x;
        situation_data.point[situation_data.count][0].z = z;
        situation_data.count++;
    }
}

void army_leader_dead_check_and_mes(void)
{
    SituArmy *army = maindata.army[0];
    SituGroupInfo *leader, *group;
    int side, i, j, enemy, mask;
    short id, leader_id;
    int one;    /* point count 1 for the group loop, set first so loop.c hoists it there */

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 12; i++, army++) {
            if (army->leader >= 255 || army->inactive)
                continue;
            leader = &group_info[side][army->leader];
            if (!check_dead_for_leader_down(leader))
                continue;
            army->inactive = 1;
            army->flag = 1;
            army->deadtime = maindata.time;
            enemy = side ^ 1;
            mask = ~(1 << i);
            maindata.alive[side]--;
            for (j = 0; j < 12; j++) {
                SituArmy *other = &maindata.army[enemy][j];
                if ((other->engaged >> i) & 1) {
                    change_army_morale(enemy, j, 50);
                    other->engaged &= mask;
                    other->contact &= mask;
                }
            }
            group = group_info[side];
            if (side == 0) {
                id = 51;
                leader_id = 52;
            } else {
                id = 11;
                leader_id = 12;
            }
            for (j = 0; j < 255; j++, group++) {
                one = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if ((DW2_REL(group->data)->state == 3 || DW2_REL(group->data)->state == 4) && group->army == i
#else
                if ((group->data->state == 3 || group->data->state == 4) && group->army == i
#endif
                    && j != army->leader && !check_dead_for_leader(group)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    PushMessage(id, DW2_REL(group->data)->name, 0, one, group->x, group->z);
#else
                    PushMessage(id, group->data->name, 0, one, group->x, group->z);
#endif
                }
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            situ_push_message(leader_id, DW2_REL(leader->data)->name, 0, leader->x, leader->z);
#else
            situ_push_message(leader_id, leader->data->name, 0, leader->x, leader->z);
#endif
        }
    }
}
