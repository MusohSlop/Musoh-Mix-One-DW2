#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "046_situmes.h"
#include "region.h"
#if DW2_PAL
#define FR(n) ((n) * 5 / 6) /* 60 Hz frame count at 50 Hz */
#else
#define FR(n) (n)
#endif

/* The player shares the actor's map cell, block coordinates and status word. */
typedef struct KoroukanPlayer {
    unsigned char pad0[8];
    union {
        unsigned short packed;
        struct {
            unsigned char x;
            signed char y;
        } axes;
    } cell;
    unsigned char block[2];
    unsigned char pad0c[0x68];
    const unsigned int *status;
} KoroukanPlayer;

extern void scenario_apear_army(int side, int army, int appear);

void scenario_koroukan_allies(void)
{
    int enemies[5] = { 3, 9, 10, 11, 12 };
    int allies[5] = { 8, 8, 13, 0, 4 };
    SituGroupInfo *group, *ally;
    const KoroukanPlayer *player;
    int i, count, target, morale, found;
    int one;    /* shared constant 1: the flag 11 call argument and message 69's point count */

    if (!algo_buff.flag[6]) {
        group = &group_info[1][2];
        situ_push_message(63, 0, 0, group->x, group->z);
        group += 2;
        situ_push_message(64, 0, 0, group->x, group->z);
        algo_buff.flag[6] = 1;
    }
    if (!algo_buff.flag[7]) {
        SituGroupInfo *leader = &group_info[1][2];
        if (check_dead_for_leader(leader)) {
            algo_buff.flag[7] = 1;
            algo_buff.flag[14] = 1;
        } else if (check_dead_for_leader_down(leader + 6)) {
            SituGroupInfo *ally_group = &group_info[0][8];
            situ_push_message(65, 0, 0, ally_group->x, ally_group->z);
            algo_buff.flag[7] = 1;
        }
    }
    if (!algo_buff.flag[8]) {
        if (maindata.map != 3 || check_dead_for_leader(&group_info[1][3])) {
            algo_buff.flag[8] = 1;
        } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            const KoroukanPlayer *pl = (const KoroukanPlayer *)SITU_PLAYER;
#else
            const KoroukanPlayer *pl = (const KoroukanPlayer *)maindata.player;
#endif
            if (pl->cell.packed != 0x20a) {
                if (pl->cell.packed == 0x30a
                    && !(*pl->status & 0x08000000)) {
                    algo_buff.flag[8] = 1;
                    situ_push_message(271, 0, 0, 0, 0);
                }
            } else {
                algo_buff.flag[8] = 1;
            }
        }
    }
    if (!algo_buff.flag[9]) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        player = (const KoroukanPlayer *)SITU_PLAYER;
#else
        player = (const KoroukanPlayer *)maindata.player;
#endif
        if ((unsigned int)(player->block[0] - 13) < 9 && (signed char)player->block[1] == 17) {
            algo_buff.flag[9] = 1;
            situ_push_message(272, 0, 0, 0, 0);
        }
    }
    if (!algo_buff.flag[10]) {
        found = 1;
        group = group_info[0];
        for (i = 0; i < 255; i++, group++) {
            if (group->hidden)
                continue;
            if ((group->map_x == 4 && group->map_y == 6) || (group->map_x == 5 && group->map_y == 5)) {
                found = 0;
                break;
            }
        }
        if (algo_buff.flag[17] || !found) {
            algo_buff.flag[10] = 1;
            situ_push_message(254, 1, 200, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        } else if (SITU_PLAYER->kills >= 100) {
#else
        } else if (maindata.player->kills >= 100) {
#endif
            algo_buff.flag[10] = 1;
            situ_push_message(66, maindata.map, 0, 0, 0);
            situ_push_message(67, 0, 0, 0, 0);
            situ_push_message(273, 0, 0, 18250.0f, 13750.0f);
            situ_push_message(254, 1, 200, 0, 0);
        }
    }
    if (!algo_buff.flag[11]) {
        SituGroupInfo *leader = &group_info[1][2];
        if (check_dead_for_leader(leader)) {
            algo_buff.flag[11] = 1;
        } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            player = (const KoroukanPlayer *)SITU_PLAYER;
#else
            player = (const KoroukanPlayer *)maindata.player;
#endif
            if ((unsigned int)(player->cell.axes.x - 5) < 3 && player->cell.axes.y == 7) {
                int army = leader->army;
                algo_buff.flag[11] = 1;
                one = 1;
                scenario_apear_army(one, army, 1);
            } else {
                found = 0;
                group = group_info[0];
                for (i = 0; i < 255; i++, group++) {
                    if (i == maindata.leader)
                        continue;
                    if (group->x >= 28000.0f && group->x <= 38000.0f && group->z >= 46000.0f
                        && group->z <= 47000.0f) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    algo_buff.flag[11] = 1;
                    situ_push_message(274, 0, 0, 32200.0f, 41400.0f);
                    situ_push_message(68, 0, 0, 32200.0f, 41400.0f);
                    situ_push_message(246, 1, group_info[1][2].army, 0, 0);
                }
            }
        }
    }
    if (!algo_buff.flag[12] && algo_buff.flag[0]) {
        algo_buff.time = maindata.time;
        count = 0;
        for (i = 0; i < 5; i++) {
            if (!check_dead_for_leader(&group_info[1][enemies[i]]))
                count++;
        }
        if (count > 0) {
            target = rand() % count;
            count = 0;
            for (i = 0; i < 5; i++) {
                group = &group_info[1][enemies[i]];
                if (check_dead_for_leader(group))
                    continue;
                if (count != target) {
                    /* situ_push_message(69, ...) spelled out so the point count shares one. */
                    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    int id = 69, kind = DW2_REL(group->data)->name;
#else
                    int id = 69, kind = group->data->name;
#endif
                    if (situation_data.count < 32) {
                        situation_data.id[situation_data.count] = id;
                        situation_data.kind[situation_data.count] = kind;
                        situation_data.timer[situation_data.count] = 0;
                        one = 1;
                        situation_data.points = one;
                        situation_data.point[situation_data.count][0].x = 0;
                        situation_data.point[situation_data.count][0].z = 0;
                        situation_data.count++;
                    }
                    }
                    break;
                }
                count++;
            }
            for (i = 0; i < 5; i++) {
                group = &group_info[1][enemies[i]];
                ally = &group_info[0][allies[i]];
                if (i == 0)
                    morale = maindata.army[0][ally->army].flag;
                else
                    morale = maindata.army[0][ally->army].flag - 100;
                if (morale < maindata.army[1][group->army].flag)
                    situ_push_message(238, group->army, morale, 0, 0);
                algo_buff.flag[12] = 1;
            }
        } else {
            algo_buff.flag[12] = 1;
        }
    }
    if (!algo_buff.flag[13]) {
        group = group_info[0];
        if (group->map_x == 7 && group->map_y == 10) {
        algo_buff.flag[13] = 1;
        situ_push_message(70, 0, 0, 0, 0);
        situ_push_message(71, 0, 0, 0, 0);
        situ_push_message(246, 1, group_info[1][0].army, 0, 0);
        situ_push_message(72, 0, 0, 39500.0f, 72500.0f);
        }
    }
    if (!algo_buff.flag[14] && algo_buff.flag[12]) {
        if (algo_buff.flag[7]) {
            if (maindata.time >= algo_buff.time + FR(3600)) {
                algo_buff.flag[14] = 1;
                situ_push_message(73, 0, 0, 0, 0);
            }
        } else {
            algo_buff.flag[14] = 1;
        }
    }
    if (!algo_buff.flag[15] && algo_buff.flag[17]) {
        algo_buff.flag[15] = 1;
        if (maindata.map != 18) {
            situ_push_message(74, 0, 0, 0, 0);
            situ_push_message(75, maindata.map, 0, 0, 0);
        }
    }
}
