/* US-only (SLUS_200.79 0x2214c8): the Japanese build has no save_comalgo (suspend save into gstatus2). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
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
typedef struct Bobj {struct Bobj *next;void *obj;u8 pad8,state,saved;} Bobj;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Soldier { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 pad0[12];short hp,hp2,max;u8 pad18[10],dead,pad29[10],level;u8 pad40[72]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad40_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad40_90[128]; void *dw2_p110[3]; u8 dw2_dw2_pad40_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad40_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad40_1a0[92]; void *dw2_p1fc; u8 dw2_pad40_200[28]; void *dw2_p21c; u8 dw2_pad40_220[48];} Soldier;
#else
typedef struct Soldier {u8 pad0[12];short hp,hp2,max;u8 pad18[10],dead,pad29[10],level;u8 pad40[592-40];} Soldier;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));u8 pad0[12];short h12;u8 pad14[2];short h16,h18;u8 pad20[2],state;u8 pad23[89]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; u8 dw2_pad23_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad23_90[128]; void *dw2_p110[3]; u8 dw2_dw2_pad23_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_dw2_pad23_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); u8 dw2_pad23_1a0[92]; void *dw2_p1fc; u8 dw2_pad23_200[28]; void *dw2_p21c; u8 dw2_pad23_220[48];Soldier soldier[8];u8 tail[12]; void *dw2_p14dc;} Unit;
#else
typedef struct Unit {u8 pad0[12];short h12;u8 pad14[2];short h16,h18;u8 pad20[2],state;u8 pad23[0x250-23];Soldier soldier[8];u8 tail[16];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main {u8 pad0[0x3e00];int bgm_num;u8 pad1[0x3e30-0x3e04];int dw2_player_off;u8 pad2[4];u8 player;u8 pad3[0x3e90-0x3e39];u8 player_no,stage,pad4[2];int mode;u8 pad5[8];} __attribute__((aligned(8))) Main;   /* dw2_player_off: DW2_MAIN_UNIT */
#else
typedef struct Main {u8 pad0[0x3e00];int bgm_num;u8 pad1[0x3e30-0x3e04];Unit *unit;u8 pad2[4];u8 player;u8 pad3[0x3e90-0x3e39];u8 player_no,stage,pad4[2];int mode;u8 pad5[8];} __attribute__((aligned(8))) Main;
#endif
typedef struct SaveBlock {DefTable defs;GroupTable groups;Algo algo;Main main;PlayerStat player;Situation situation;unsigned long long event;u8 list[128];Wall wall;u8 saved;u8 tail[0x12c10-0x12c02];} SaveBlock;
typedef struct GameFlowStatus2 {SaveBlock musou,free;} GameFlowStatus2;
typedef struct GameStatus {u8 pad[0x17b0];PlayerStat player[2];} __attribute__((aligned(8))) GameStatus;
typedef struct PlayerData {u8 pad[0x12];short bgm_num;} PlayerData;
extern Main maindata;extern GroupTable group_info;extern DefTable group_def_data;extern Algo algo_buff;extern GameFlowStatus2 gstatus2;extern GameStatus gstatus;
extern Situation situation_data;extern PlayerData gPlayerData;extern Unit *unit_group;extern Bobj *pBobjHead;
extern unsigned char field_wall_data[33][33];
extern unsigned long long GetEventTable(void);
extern void save_engi_data(void),FlushCache(int);

void save_comalgo(void)
{
    SaveBlock *save;
    Group *g;
    Unit *u;
    Soldier *s;
    Bobj *p;
    int i;
    int heal;
    int j;

    maindata.bgm_num = gPlayerData.bgm_num;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    u = DW2_MAIN_UNIT(Unit, maindata.dw2_player_off);
#else
    u = maindata.unit;
#endif
    u->h18 = u->h12 = u->h16;
    if (u->state == 4) group_def_data.d[0][maindata.player].saved = 4;
    else group_def_data.d[0][maindata.player].saved = 1;
    g = &group_info.g[0][maindata.player];
    s = unit_group[144].soldier;
    switch (s->level / 3) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    case 1: DW2_REL(g->def)->state = 149; break;
#else
    case 1: g->def->state = 149; break;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    case 2: DW2_REL(g->def)->state = 170; break;
#else
    case 2: g->def->state = 170; break;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    case 3: DW2_REL(g->def)->state = 212; break;
#else
    case 3: g->def->state = 212; break;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    case 4: DW2_REL(g->def)->state = 191; break;
#else
    case 4: g->def->state = 191; break;
#endif
    case 0:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    default: DW2_REL(g->def)->state = 128; break;
#else
    default: g->def->state = 128; break;
#endif
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(g->def)->type = 0;
#else
    g->def->type = 0;
#endif
    heal = 255;
    for (i = 0; i < 8; i++) {
        s = &unit_group[144].soldier[i];
        if (!s->dead) {
            s->hp += heal;
            s->hp2 = s->hp;
            if (s->max < s->hp) s->hp = s->max;
        }
    }
    if (maindata.mode == 7) save = &gstatus2.free;
    else save = &gstatus2.musou;
    save->saved = 1;
    save->defs = group_def_data;
    save->groups = group_info;
    save->wall = *(Wall *)field_wall_data;
    save->algo = algo_buff;
    save->main = maindata;
    save->player = *(PlayerStat *)((u8 *)&gstatus + 0x17b0 + maindata.player_no * sizeof(PlayerStat));
    save->situation = situation_data;
    save->event = GetEventTable();
    p = pBobjHead;
    save->list[0] = p->saved;
    j = 0;
    p = p->next;
    if (p) {
        do {
            j++;
            if (j >= 128) break;
            save->list[j] = p->saved;
            p = p->next;
        } while (p);
    }
    if (maindata.mode == 4) save_engi_data();
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
}
#endif
