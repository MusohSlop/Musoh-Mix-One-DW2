#include "046_situmes.h"

void army_leader_dead_check_and_mes(void)
{
    SituArmy *army = maindata.army[0];
    SituArmy *other;
    SituGroupInfo *leader, *group;
    int side, i, j, enemy, mask;
    short id, leader_id;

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
            other = maindata.army[enemy];
            mask = ~(1 << i);
            maindata.alive[side]--;
            for (j = 0; j < 12; j++, other++) {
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
                if ((group->data->state == 3 || group->data->state == 4) && group->army == i
                    && j != army->leader && !check_dead_for_leader(group)) {
                    situ_push_message(id, group->data->name, 0, group->x, group->z);
                }
            }
            situ_push_message(leader_id, leader->data->name, 0, leader->x, leader->z);
        }
    }
}
