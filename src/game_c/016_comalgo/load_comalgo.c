/* US-only (SLUS_200.79 0x21eb68): the Japanese build has no load_comalgo (resume a suspended battle from gstatus2). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#endif
#include "region.h"

#if DW2_REGION >= DW2_REGION_US
typedef unsigned char u8;
typedef struct Def {
    unsigned short x, z;
    u8 direction, dest, pad6[2];
    unsigned short hp;
    u8 character, state, pad12[2];
    u8 unit_count, leader, category, saved, type, appearance, pad20, target, pad22[10];
} Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 direction,pad29,from[2],near[2],dest[2],oldDest[2],unit_count,pad39;short timer,hp,current,max;u8 side,move,wait,killer,index,slot,flags,field,target,inactive,army,kills;short timer2,totalKills;int score;short a44,a46,a48;u8 a4a,level;DW2_REL32(Def) def;} Group;
#else
typedef struct Group {float x,z,oldx,oldz,targetx,targetz,angle;u8 direction,pad29,from[2],near[2],dest[2],oldDest[2],unit_count,pad39;short timer,hp,current,max;u8 side,move,wait,killer,index,slot,flags,field,target,inactive,army,kills;short timer2,totalKills;int score;short a44,a46,a48;u8 a4a,level;Def*def;} Group;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Algo {u8 pad[60];DW2_REL32(void) scenario;int bgm;u8 rest[12];} __attribute__((aligned(8))) Algo;
#else
typedef struct Algo {u8 pad[60];void *scenario;int bgm;u8 rest[12];} __attribute__((aligned(8))) Algo;
#endif
typedef struct DefTable {Def d[2][255];} __attribute__((aligned(8))) DefTable;
typedef struct GroupTable {Group g[2][255];} __attribute__((aligned(8))) GroupTable;
typedef struct Wall {u8 d[33][33];} Wall;
typedef struct PlayerStat {u8 d[48];} __attribute__((aligned(8))) PlayerStat;
typedef struct Situation {u8 d[2296];} __attribute__((aligned(8))) Situation;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a Cobject (link at 0x18, flags at 0x2a) and its Gobject (attr at 0x28) */
typedef struct Mobj2 {void *dw2_p0[3];u8 pad[16];int flags;} Mobj2;
typedef struct Mobj {void *dw2_p0[3];Mobj2 *sub;void *dw2_p10;u8 pad16[2];unsigned short flags;} Mobj;
#else
typedef struct Mobj2 {u8 pad[28];int flags;} Mobj2;
typedef struct Mobj {u8 pad[12];Mobj2 *sub;u8 pad16[6];unsigned short flags;} Mobj;
#endif
typedef struct Bobj {struct Bobj *next;Mobj *obj;u8 pad8,state,saved;} Bobj;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef Dw2FieldGroup Unit;
#else
typedef struct Unit {u8 pad[5330];short index,inactive;u8 end[10];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main {u8 pad0[0x3e30];int dw2_player_off;u8 pad1[4];u8 player;u8 pad2[7];int counts[2];u8 pad3[0x3e91-0x3e48];u8 stage,pad4[2];int mode;u8 pad5[4];unsigned short resume;u8 pad6[2];} __attribute__((aligned(8))) Main;   /* dw2_player_off: DW2_MAIN_UNIT */
#else
typedef struct Main {u8 pad0[0x3e30];Unit *unit;u8 pad1[4];u8 player;u8 pad2[7];int counts[2];u8 pad3[0x3e91-0x3e48];u8 stage,pad4[2];int mode;u8 pad5[4];unsigned short resume;u8 pad6[2];} __attribute__((aligned(8))) Main;
#endif
typedef struct SaveBlock {DefTable defs;GroupTable groups;Algo algo;Main main;PlayerStat player;Situation situation;unsigned long long event;u8 list[128];Wall wall;u8 saved;u8 tail[0x12c10-0x12c02];} SaveBlock;
typedef struct GameFlowStatus2 {SaveBlock musou,free;} GameFlowStatus2;
extern Main maindata;extern GroupTable group_info;extern DefTable group_def_data;extern Algo algo_buff;extern GameFlowStatus2 gstatus2;
extern Unit *unit_group;extern Bobj *pBobjHead;
extern unsigned char scenario_data[8][272];
extern void *memalign(int,int);
extern int NowBgmVolumGet(void),check_player_around(Group*);
extern void srand(unsigned),SetEventTable(unsigned long long),dead_check(Group*,int),env_sound_set(int),read_data(int),init_map_info(int),
    set_map_info(void),change_map_info_status(void),get_nearest_ud_point(u8*,u8*,int,u8),set_to_unit_group(Group*,Unit*,int),
    calc_mutual_dist(int),get_next_field(Group*),init_maindata_unit_cnt(int,int),scenario_open_door_init(void),scenario_open_door_load(void),
    load_player_for_algo(void);

void load_comalgo(void)
{
    SaveBlock *save;
    Group *g;
    Bobj *p;
    int side, i, j, k;
    u8 point[2];

    /* FAKEMATCH: none intended: volatile is the EE Timer0 COUNT read (0x10000800, same idiom as init_comalgo);
       a plain read schedules differently (score 18). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* PC: the timer's count from the port (port/src/platform.c) */
        extern unsigned int dw2_timer_count(void);
        srand(dw2_timer_count());
    }
#else
    srand(*(volatile unsigned *)0x10000800);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unit_group = dw2_field_open(sizeof(Unit));
#else
    unit_group = memalign(16, 145 * sizeof(Unit));
#endif
    if (maindata.mode == 7) save = &gstatus2.free;
    else save = &gstatus2.musou;
    SetEventTable(save->event);
    maindata = save->main;
    maindata.resume = 1;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    maindata.dw2_player_off = DW2_MAIN_UNIT_OFF(&unit_group[144]);
#else
    maindata.unit = &unit_group[144];
#endif
    algo_buff = save->algo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL_SET(algo_buff.scenario, scenario_data[maindata.stage]);
#else
    algo_buff.scenario = scenario_data[maindata.stage];
#endif
    group_def_data = save->defs;
    group_info = save->groups;
    g = group_info.g[0];
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 255; i++, g++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            g->slot = 145; DW2_REL_SET(g->def, &group_def_data.d[side][i]);
#else
            g->slot = 145; g->def = &group_def_data.d[side][i];
#endif
            if (!g->inactive && g->hp <= 0) {g->unit_count = 0; g->max = 0; g->current = 0; g->hp = 0; dead_check(g, 0);}
        }
    }
    algo_buff.bgm = NowBgmVolumGet();
    env_sound_set(1);
    read_data(0);
    init_map_info(0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {Unit *u = unit_group; int k; for (k = DW2_FIELD_SLOTS - 1; k >= 0; k--, u++) {u->index = 255; u->inactive = 1;}}
#else
    {Unit *u = unit_group; int k; for (k = 144; k >= 0; k--, u++) {u->index = 255; u->inactive = 1;}}
#endif
    point[0] = group_info.g[0][maindata.player].from[0];
    point[1] = group_info.g[0][maindata.player].from[1];
    set_map_info();
    change_map_info_status();
    g = group_info.g[0];
    for (side = 0; side < 2; side++) for (i = 0; i < 255; i++, g++) {
        if (!g->inactive) {g->near[1] = 0; g->near[0] = 0; get_nearest_ud_point(g->dest, g->near, side, g->flags);}
        if (side == 0 && i == maindata.player) {
            g->slot = 144;
            set_to_unit_group(g, &unit_group[g->slot], 1);
            continue;
        }
        if (g->inactive || !check_player_around(g)) continue;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        for (j = 0; j < DW2_FIELD_SLOTS; j++) {
            if (!DW2_SLOT_KEPT(j) && unit_group[j].index == 255) {
                DW2_SLOT_SET(g->slot, j);
#else
        for (j = 0; j < 144; j++) {
            if (unit_group[j].index == 255) {
                g->slot = j;
#endif
                set_to_unit_group(g, &unit_group[j], 1);
                break;
            }
        }
    }
    g = &group_info.g[0][maindata.player];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(g->def)->state = 254;
#else
    g->def->state = 254;
#endif
    calc_mutual_dist(1);
    g = group_info.g[0];
    for (side = 0; side < 2; side++) for (i = 0; i < 255; i++, g++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (!g->inactive) {int t = DW2_REL(g->def)->type; if (!((t == 2 || t == 5 || t == 7 || t == 4 || t == 8) && g->wait && g->move != 4)) get_next_field(g);}
#else
        if (!g->inactive) {int t = g->def->type; if (!((t == 2 || t == 5 || t == 7 || t == 4 || t == 8) && g->wait && g->move != 4)) get_next_field(g);}
#endif
    }
    g = group_info.g[0];
    for (side = 0; side < 2; side++) {
        int n = maindata.counts[side];
        for (i = 0; i < 255; i++, g++) if (!g->inactive) n += g->unit_count;
        init_maindata_unit_cnt(side, n);
    }
    scenario_open_door_init();
    scenario_open_door_load();
    p = pBobjHead;
    k = 0;
    do {
        if (p->state < 2) {
            Mobj *o;
            Mobj2 *sub;
            if (save->list[k] == 0) {o = p->obj; sub = o->sub; p->saved = 0; sub->flags |= 0x20000; o->flags &= ~1;}
            else if (save->list[k] >= 2) {o = p->obj; sub = o->sub; p->saved = 4; sub->flags |= 0x20000; o->flags &= ~1;}
        }
        p = p->next;
        if (!p) break;
        k++;
    } while (k < 128);
    load_player_for_algo();
}
#endif
