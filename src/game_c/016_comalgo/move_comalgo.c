#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#define MC_SLOTS DW2_FIELD_SLOTS
#else
#define MC_SLOTS 145
#endif
typedef unsigned char u8;

typedef struct { float x, z; } Pair;

typedef struct {
    u8 pad00[16];
    u8 kind, style, state, behavior;
    u8 pad14[12];
} Definition;

typedef struct {
    Pair pos;
    u8 pad08[22];
    u8 row, col;
    u8 pad20[6];
    u8 unit_count;
    u8 pad27[10];
    u8 move, wait, killer, index, slot, field_flags;
    u8 pad37[2], dead;
    u8 pad3a[18];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(Definition) definition;
#else
    Definition *definition;
#endif
} Info;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u8 pad00[23], action;
    u8 pad18[4], dead, visible;
    u8 pad1e[82]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad1e_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad1e_8c_90[128]; void *dw2_p110[3]; u8 dw2_dw2_dw2_pad1e_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_dw2_pad1e_8c_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad1e_8c_1a0[92]; void *dw2_p1fc; u8 dw2_pad1e_200[28]; void *dw2_p21c; u8 dw2_pad1e_220[48];
} Unit;
#else
typedef struct {
    u8 pad00[23], action;
    u8 pad18[4], dead, visible;
    u8 pad1e[562];
} Unit;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    Unit unit[9];
    u8 side, leader;
    short info_index;
    unsigned short inactive;
    u8 pad14d6[6];
    Definition *definition;
} Group;
#else
typedef struct {
    Unit unit[9];
    u8 side, leader;
    short info_index;
    unsigned short inactive;
    u8 pad14d6[6];
    Definition *definition;
} Group;
#endif

typedef struct {
    u8 active, move, row, col, field_flags, dead, slot, style;
    Pair pos;
} Snapshot;

typedef struct {
    u8 route_count[2], route_start[2];
    u8 pad04[8], route_side, pad0d[67];
} Algo;

extern Group *unit_group;
extern Info group_info[2][255];
extern Snapshot *enemy_for_check_org, *enemy_for_check;
extern Algo algo_buff;
extern int gGameMode;
extern struct { char pad[15972]; int elapsed; } maindata;
extern void renew_frame(Unit *),
            get_next_field(Info *),
            set_to_unit_group(Info *, Group *, int),
            unit_algo(Group *),
            group_algo(Info *),
            group_resurrection(Info *),
            result_refrection(Info *),
            unit_to_group(Group *),
            change_map_info_status(void),
            morale_auto_inclease(int),
            army_data_calc(void),
            army_leader_dead_check_and_mes(void),
            calc_total_morale(void),
            env_sound_for_unit_cnt(int),
            scenario_happen(void),
            check_game_end(void),
            set_map_info(void);
extern int check_player_around(Info *);

void move_comalgo(void)
{
    int total = 0, i, j, k, l;
    Group *g;
    Info *info;
    Snapshot *snap;

    g = unit_group;
    for (i = 0; i < MC_SLOTS; i++, g++) {
        if (!g->inactive) {
            Unit *u = g->unit;
            for (l = 0; l < 9; l++, u++) {
                if (u->action) {
                    if (!u->dead)
                        renew_frame(u);
                    else if (u->visible)
                        renew_frame(u);
                }
            }
        }
    }

    algo_buff.route_side ^= 1;
    i = algo_buff.route_side;
    algo_buff.route_count[i] = 0;
    {
        k = algo_buff.route_start[i];
        for (j = 0; j < 255; j++) {
            info = &group_info[i][(k + j) % 255];
            if (info->dead)
                continue;
            if (info->wait && info->move != 4) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                Definition *d = DW2_REL(info->definition);
#else
                Definition *d = info->definition;
#endif
                if (d->state == 2 || d->state == 5 || d->state == 7 || d->state == 4 || d->state == 8)
                    continue;
                if (d->state == 0 && !(gGameMode & 8))
                    continue;
            }
            get_next_field(info);
            algo_buff.route_start[i] = (k + j + 1) % 255;
            if (++algo_buff.route_count[i] >= 1)
                break;
        }
    }

    info = group_info[0];
    snap = enemy_for_check_org;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 255; j++, info++, snap++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            snap->active = DW2_REL(info->definition)->state;
#else
            snap->active = info->definition->state;
#endif
            snap->dead = info->dead;
            snap->move = info->move;
            snap->row = info->row;
            snap->col = info->col;
            snap->field_flags = info->field_flags;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_SLOT_SET(snap->slot, DW2_SLOT(info->slot));
#else
            snap->slot = info->slot;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            snap->style = DW2_REL(info->definition)->style;
#else
            snap->style = info->definition->style;
#endif
            snap->pos = info->pos;
        }

    if (!(gGameMode & 992)) {
        info = group_info[0];
        for (i = 0; i < 2; i++)
            for (j = 0; j < 255; j++, info++) {
                if (!info->dead && info->slot == 145 && check_player_around(info)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    for (k = 0; k < DW2_FIELD_SLOTS; k++)
                        if (!DW2_SLOT_KEPT(k) && (unit_group + k)->inactive) {
                            DW2_SLOT_SET(info->slot, k);
#else
                    for (k = 0; k < 144; k++)
                        if ((unit_group + k)->inactive) {
                            info->slot = k;
#endif
                            set_to_unit_group(info, &unit_group[k], maindata.elapsed == 0);
                            break;
                        }
                }
            }
    }

    g = unit_group;
    for (i = 0; i < MC_SLOTS; i++, g++) {
        if (!g->inactive && g->info_index < 255) {
            if (g->side) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
            unit_algo(g);
            if (g->side == 1)
                total += group_info[g->side][g->info_index].unit_count;
        }
    }
    if (!(gGameMode & 992)) {
        info = group_info[0];
        for (i = 0; i < 2; i++) {
            if (i) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
            for (j = 0; j < 255; j++, info++) {
                if (j % 4 == maindata.elapsed % 4 && !info->dead && info->slot == 145)
                    group_algo(info);
            }
        }
    }

    info = group_info[0];
    for (i = 0; i < 2; i++) {
        if (i) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
        for (j = 0; j < 255; j++, info++)
            if (info->dead)
                group_resurrection(info);
    }
    info = group_info[0];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 255; j++, info++)
            result_refrection(info);

    g = unit_group;
    for (i = 0; i < MC_SLOTS; i++, g++)
        unit_to_group(g);

    change_map_info_status();
    morale_auto_inclease(1);
    army_data_calc();
    army_leader_dead_check_and_mes();
    calc_total_morale();
    env_sound_for_unit_cnt(total);
    scenario_happen();
    check_game_end();
    set_map_info();
    if (!(gGameMode & 1010))
        maindata.elapsed++;
}
