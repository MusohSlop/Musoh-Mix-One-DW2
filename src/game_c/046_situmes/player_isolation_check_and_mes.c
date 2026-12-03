#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "region.h"

void player_isolation_check_and_mes(SituGroupInfo *group, SituPlayer *player)
{
    int alone = 0;
    int i, choice, army;
    int timer, kind;    /* shared by the three messages: one register each (t1, a3), so the tails do not cross-jump */

    for (i = 0; i < 9; i++) {
        int x = group->map_x, dx = i % 3 - 1, dy = i / 3 - 1;
        if ((signed char)map_info[(x + dx) * 16 + group->map_y + dy].groups[group->side] >= 1)
            alone = 1;
    }
    if (alone == 0 && (signed char)map_info[group->map_x * 16 + group->map_y].groups[group->side ^ 1] >= 3
        && player->life < player->life_max / 2 && maindata.isolation_timer == 0) {
        #if DW2_PAL
        maindata.isolation_timer = 3000; /* 50 Hz */
#else
        maindata.isolation_timer = 3600;
#endif
        if (group->soldiers < 2) {
            if (group->index == 0)
                goto done;
            choice = 2;
        } else {
            choice = rand() % 3;
        }
        if (choice == 2) {
            if (group->index != 0) {
                timer = player->mes_timer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                kind = DW2_REL(group_info[group->side][0].data)->name;
#else
                kind = group_info[group->side][0].data->name;
#endif
                situ_push_message(46, kind, timer, 0, 0);
            } else {
                army = get_rand_army(0, group->army);
                if (army != group->army) {
                    SituGroupInfo *speaker = &group_info[0][situ_army(0, army)->leader];

                    timer = player->mes_timer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    kind = DW2_REL(speaker->data)->name;
#else
                    kind = speaker->data->name;
#endif
                    situ_push_message(47, kind, timer, 0, 0);
                }
            }
        } else {
            timer = player->mes_timer;
            kind = 127;
            situ_push_message(choice + 44, kind, timer, 0, 0);
        }
    }
done:
    if (maindata.isolation_timer != 0)
        maindata.isolation_timer--;
}
