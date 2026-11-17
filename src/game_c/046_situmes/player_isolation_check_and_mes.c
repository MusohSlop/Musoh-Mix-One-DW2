#include "046_situmes.h"

static __inline__ void queue_isolation_message(int timer, int id, SituData *queue)
{
    if (queue->count < 32) {
        queue->id[queue->count] = id;
        queue->kind[queue->count] = 127;
        queue->timer[queue->count] = timer;
        queue->points = 1;
        (*(queue->point + queue->count))[0].x = 0.0f;
        (*(queue->point + queue->count))[0].z = 0.0f;
        queue->count++;
    }
}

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
                    SituGroupInfo *speaker = &group_info[0][situ_army(0, army)->leader];

                    situ_push_message(47, speaker->data->name, player->mes_timer, 0, 0);
                }
            }
        } else {
            queue_isolation_message(player->mes_timer, choice + 44, &situation_data);
        }
    }
done:
    if (maindata.isolation_timer != 0)
        maindata.isolation_timer--;
}
