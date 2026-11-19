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
    Definition *definition;
} Info;

typedef struct {
    u8 pad00[23], action;
    u8 pad18[4], dead, visible;
    u8 pad1e[562];
} Unit;

typedef struct {
    Unit unit[9];
    u8 side, leader;
    short info_index;
    unsigned short inactive;
    u8 pad14d6[6];
    Definition *definition;
} Group;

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
    int total = 0, i, j, side;
    Group *g;
    Info *info;
    Snapshot *snap;

    g = unit_group;
    for (i = 0; i < 145; i++, g++) {
        if (!g->inactive) {
            Unit *u = g->unit;
            for (j = 0; j < 9; j++, u++) {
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
    side = algo_buff.route_side;
    algo_buff.route_count[side] = 0;
    {
        int start = algo_buff.route_start[side];
        for (i = 0; i < 255; i++) {
            info = &group_info[side][(start + i) % 255];
            if (info->dead)
                continue;
            if (info->wait && info->move != 4) {
                int state = info->definition->state;
                if (state == 2 || state == 5 || state == 7 || state == 4 || state == 8)
                    continue;
                if (state == 0 && !(gGameMode & 8))
                    continue;
            }
            get_next_field(info);
            algo_buff.route_start[side] = (start + i + 1) % 255;
            if (++algo_buff.route_count[side] >= 1)
                break;
        }
    }

    info = group_info[0];
    snap = enemy_for_check_org;
    for (side = 0; side < 2; side++)
        for (i = 0; i < 255; i++, info++, snap++) {
            snap->active = info->definition->state;
            snap->dead = info->dead;
            snap->move = info->move;
            snap->row = info->row;
            snap->col = info->col;
            snap->field_flags = info->field_flags;
            snap->slot = info->slot;
            snap->style = info->definition->style;
            snap->pos = info->pos;
        }

    if (!(gGameMode & 992)) {
        info = group_info[0];
        for (side = 0; side < 2; side++)
            for (i = 0; i < 255; i++, info++) {
                if (!info->dead && info->slot == 145 && check_player_around(info)) {
                    for (j = 0; j < 144; j++)
                        if ((unit_group + j)->inactive) {
                            info->slot = j;
                            set_to_unit_group(info, &unit_group[j], maindata.elapsed == 0);
                            break;
                        }
                }
            }
    }

    g = unit_group;
    for (i = 0; i < 145; i++, g++) {
        if (!g->inactive && g->info_index < 255) {
            if (g->side) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
            unit_algo(g);
            if (g->side == 1)
                total += (group_info[g->side] + g->info_index)->unit_count;
        }
    }
    if (!(gGameMode & 992)) {
        info = group_info[0];
        for (side = 0; side < 2; side++) {
            if (side) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
            for (i = 0; i < 255; i++, info++) {
                if (i % 4 == maindata.elapsed % 4 && !info->dead && info->slot == 145)
                    group_algo(info);
            }
        }
    }

    info = group_info[0];
    for (side = 0; side < 2; side++) {
        if (side) enemy_for_check = enemy_for_check_org; else enemy_for_check = enemy_for_check_org + 255;
        for (i = 0; i < 255; i++, info++)
            if (info->dead)
                group_resurrection(info);
    }
    info = group_info[0];
    for (side = 0; side < 2; side++)
        for (i = 0; i < 255; i++, info++)
            result_refrection(info);

    g = unit_group;
    for (i = 0; i < 145; i++, g++)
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
