#include "046_situmes.h"

void player_isolation_check_and_mes(SituGroupInfo *group, SituPlayer *player)
{
    int alone = 0;
    int i, x, y, side, choice, army;

    x = group->map_x;
    y = group->map_y;
    side = group->side;
    for (i = 0; i < 9; i++) {
        int dx = i % 3 - 1, dy = i / 3 - 1;
        if ((signed char)map_info[(x + dx) * 16 + y + dy].groups[side] >= 1)
            alone = 1;
    }
    if (alone == 0 && (signed char)map_info[x * 16 + y].groups[group->side ^ 1] >= 3
        && player->life < player->life_max / 2 && maindata.isolation_timer == 0) {
        maindata.isolation_timer = 3600;
        if (group->soldiers < 2) {
            if (group->index == 0)
                goto done;
            choice = 2;
        } else {
            choice = rand() % 3;
        }
        if (choice == 2) {
            if (group->index != 0) {
                situ_push_message(46, group_info[group->side][0].data->name, player->mes_timer, 0, 0);
            } else {
                army = get_rand_army(0, group->army);
                if (army != group->army) {
                    situ_push_message(47, group_info[0][maindata.army[0][army].leader].data->name,
                                      player->mes_timer, 0, 0);
                }
            }
        } else {
            situ_push_message(choice + 44, 127, player->mes_timer, 0, 0);
        }
    }
done:
    if (maindata.isolation_timer != 0)
        maindata.isolation_timer--;
}
