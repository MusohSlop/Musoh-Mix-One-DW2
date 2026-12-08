#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#include "field_slots.h"   /* EVERY UNIT DRAWN: every group on the field */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* set_to_unit_group: deploy group g into the 9-unit slot u (leader + 8 followers placed on the
   formation around it).  wave6/big5 first draft from m2c; layouts after include/026_unitalgo.h. */
#include "ee_macros.h"
#include "region.h"
typedef unsigned char u8;

enum { ACTORS_PER_GROUP = 9, FORMATION_COUNT = 2, MEMBER_LEVEL_COUNT = 4,
       UNIT_DATA_COUNT = 256, FIRST_RESERVED_GROUP = 251 };
typedef struct { float v[4]; } __attribute__((aligned(16))) SgVec;
typedef struct { SgVec m[4]; } SgMat;
typedef struct SgDef {
    unsigned short x, z;        /* 0x00 */
    u8 direction, dest, pad6[2];/* 0x04 */
    unsigned short hp;          /* 0x08 */
    u8 character, sub;          /* 0x0a */
    u8 attack, defense;         /* 0x0c */
    u8 units, leader, category, kind, type, appearance, pad14, target, morale, rank; /* 0x0e */
    u8 pad18[8];
} SgDef;
typedef struct SgGroup {
    float x, z, oldx, oldz, targetx, targetz, angle; /* 0x00 */
    u8 direction, pad1d, from[2], near[2], dest[2], oldDest[2], units, pad27; /* 0x1c */
    short timer, hp, current, max;                   /* 0x28 */
    u8 side, move, wait, killer, index, slot, flags, field, target, inactive, army, kills; /* 0x30 */
    short timer2, totalKills;                        /* 0x3c */
    int score;                                       /* 0x40 */
    short a44, a46, a48;                             /* 0x44 */
    u8 a4a, level;                                   /* 0x4a */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(SgDef) def;                                      /* 0x4c */
#else
    SgDef *def;                                      /* 0x4c */
#endif
} SgGroup;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct SgUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float dst[2];               /* 0x00: formation target x,z (leader: heading) */
    signed char cell[2];        /* 0x08 */
    signed char block[2];       /* 0x0a */
    short hp, hpmax;            /* 0x0c */
    unsigned short life, lifemax; /* 0x10 */
    u8 index, side, kind, action, target, enemy, mode, slot, dead, visible; /* 0x14 */
    signed char attack, defense;/* 0x1e */
    u8 a20, a21, level;         /* 0x20 */
    signed char a23, a24;       /* 0x23 */
    u8 a25, a26, a27, a28;      /* 0x25 */
    signed char locus;          /* 0x29 */
    u8 a2a, a2b, a2c, kills, a2e, a2f; /* 0x2a */
    unsigned short totalKills;  /* 0x30 */
    short wait;                 /* 0x32 */
    char pad34[2];
    short a36, a38, a3a;        /* 0x36 */
    float range, face, pitch;   /* 0x3c */
    int value;                  /* 0x48 */
    u8 flags, army;             /* 0x4c */
    char pad4e[2];
    u8 motion[0x0c];            /* 0x50 */
    float heading;              /* 0x5c */
    char pad60[16]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_pad60_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad60_90[4];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    SgVec world;               /* 0xa0 */
    char padb0[96]; void *dw2_p110[3]; char dw2_padb0_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_padb0_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_padb0_1a0[64];
    u8 active;                  /* 0x1e0 */
    char pad1e1[27]; void *dw2_p1fc; char dw2_pad1e1_200[28]; void *dw2_p21c; char dw2_pad1e1_220[48];
} SgUnit;                       /* 0x250 */
#else
typedef struct SgUnit {
    float dst[2];               /* 0x00: formation target x,z (leader: heading) */
    signed char cell[2];        /* 0x08 */
    signed char block[2];       /* 0x0a */
    short hp, hpmax;            /* 0x0c */
    unsigned short life, lifemax; /* 0x10 */
    u8 index, side, kind, action, target, enemy, mode, slot, dead, visible; /* 0x14 */
    signed char attack, defense;/* 0x1e */
    u8 a20, a21, level;         /* 0x20 */
    signed char a23, a24;       /* 0x23 */
    u8 a25, a26, a27, a28;      /* 0x25 */
    signed char locus;          /* 0x29 */
    u8 a2a, a2b, a2c, kills, a2e, a2f; /* 0x2a */
    unsigned short totalKills;  /* 0x30 */
    short wait;                 /* 0x32 */
    char pad34[2];
    short a36, a38, a3a;        /* 0x36 */
    float range, face, pitch;   /* 0x3c */
    int value;                  /* 0x48 */
    u8 flags, army;             /* 0x4c */
    char pad4e[2];
    u8 motion[0x0c];            /* 0x50 */
    float heading;              /* 0x5c */
    char pad60[0x34];
    float desiredHeading;       /* 0x94 */
    char pad98[8];
    SgVec world;               /* 0xa0 */
    char padb0[0x130];
    u8 active;                  /* 0x1e0 */
    char pad1e1[0x6f];
} SgUnit;                       /* 0x250 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct SgUnits { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    SgUnit unit[ACTORS_PER_GROUP];
    u8 side, leader;            /* 0x14d0 */
    short index, inactive;       /* 0x14d2 */
    char pad14d6[6];
    SgDef *def;                 /* 0x14dc */
} SgUnits;
#else
typedef struct SgUnits {
    SgUnit unit[ACTORS_PER_GROUP];
    u8 side, leader;            /* 0x14d0 */
    short index, inactive;       /* 0x14d2 */
    char pad14d6[6];
    SgDef *def;                 /* 0x14dc */
} SgUnits;
#endif
typedef struct { u8 attack, p1, defense, kind, level, speed, sub; } SgUnitData;
typedef struct {
    int capacity, level, skill;
    int hp, attack, defense;
} MemberGrades;
typedef struct {
    u8 name_id;
    u8 attributes[2];
} MemberLevel;
extern SgUnitData unit_data_table[UNIT_DATA_COUNT];
extern MemberLevel mem_lev_to[MEMBER_LEVEL_COUNT];
extern SgVec formation_data[FORMATION_COUNT][ACTORS_PER_GROUP];
extern struct {
    char pad[0x3e10];
    MemberGrades member;
    char pad3e28[0x3e90 - 0x3e28];
    u8 character, scenario, difficulty;
#if DW2_REGION >= DW2_REGION_US
    u8 pad3e93[0x3e9c - 0x3e93];
    unsigned short keep_leader_life; /* 0x3e9c: read only by the US build */
#endif
} maindata;
extern int fptosi(float);
extern int get_locus_id(const SgGroup *group);
extern int can_put_block(SgGroup *, int, int);
extern void init_motion_table(void *, int), InitItemResult(SgUnit *);
extern void set_unit_kind(SgUnit *, int), sceVu0ApplyMatrix(SgVec *, SgMat *, SgVec *);

#define SG_PI 3.1415927f
static __inline__ float sg_wrap(float a)
{
    float result;
    if (a > SG_PI) result = a - 2.0f * SG_PI;
    else {
        result = a;
        if (result <= -SG_PI) result += 2.0f * SG_PI;
    }
    return result;
}

void set_to_unit_group(SgGroup *g, SgUnits *us, int place)
{
    SgVec v;
    SgMat m;
    SgUnit *u;
    int locus, n, rest, j, type;

    locus = get_locus_id(g);
    {
        u8 side = g->side;
        u8 index;
        us->side = side;
        index = g->index;
        us->leader = 0;
        us->index = index;
        us->inactive = 0;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    us->def = DW2_REL(g->def);
#else
    us->def = g->def;
#endif
    u = &us->unit[0];
    u->hpmax = u->hp = g->hp;
    {
        short current = g->current;
        short hp = g->hp;
        u8 units = g->units;
        u8 x = g->from[0];

        u->cell[0] = x;
        rest = current - hp;
        n = units - 1;
        if (rest < n) rest = n;
        u->cell[1] = g->from[1];
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->def)->type != 4) {
#else
    if (g->def->type != 4) {
#endif
        can_put_block(g, place, g->flags);
        u->desiredHeading = g->angle;
    } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        u->desiredHeading = sg_wrap(ee_div_s(DW2_REL(g->def)->direction * 45.0f * SG_PI, 180.0f));
#else
        u->desiredHeading = sg_wrap(ee_div_s(g->def->direction * 45.0f * SG_PI, 180.0f));
#endif
    }
    {
        float z;
        u->world.v[0] = g->x;
        u->world.v[1] = -100000.0f;
        z = g->z;
        u->world.v[2] = z;
        u->world.v[3] = 1.0f;
    }
    u->block[0] = fptosi(g->x) / 1000;
    u->block[1] = fptosi(g->z) / 1000;
    u->dst[0] = sg_wrap(ee_div_s(g->direction * 45.0f * SG_PI, 180.0f));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_SLOT_SET(u->slot, DW2_SLOT(g->slot));
#else
    u->slot = g->slot;
#endif
    u->action = us->def->category;
    u->index = 0;
    u->side = g->side;
    u->visible = 1;
    u->target = 9;
    u->enemy = 145;
    u->dead = 0;
    u->a21 = 0;
    u->a20 = 4;
    u->wait = 0;
    u->range = 1000000.0f;
    u->face = u->pitch = 0.0f;
    u->totalKills = g->totalKills;
    u->kills = g->kills;
    u->value = g->score;
    switch (g->move) {
    case 0: u->mode = 0; break;
    case 1: u->mode = 1; break;
    case 2: u->mode = 2; break;
    case 3: u->mode = 4; break;
    }
    u->a25 = unit_data_table[us->def->character].attack;
    u->a26 = unit_data_table[us->def->character].defense;
    u->a27 = unit_data_table[us->def->character].kind;
    u->a28 = unit_data_table[us->def->character].level;
    u->locus = locus;
    u->a2a = unit_data_table[us->def->character].speed;
    if (!MOD_ON(NO_ITEM_USE))       /* (0x21db74: the store is not made; the leader carries no items to use) */
        u->level = g->level;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    u->a2b = DW2_REL(g->def)->morale;
#else
    u->a2b = g->def->morale;
#endif
    u->a2c = 0;
    u->army = g->army;
    u->flags = g->flags;
    u->a2e = 0;
    u->attack = us->def->attack;
    u->defense = us->def->defense;
    u->life = us->def->hp;
    u->a2f = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->def)->type == 0) {
#else
    if (g->def->type == 0) {
#endif
        u->a23 = 9;
        u->a24 = 7;
#if DW2_REGION >= DW2_REGION_US
        if (maindata.keep_leader_life)
            u->lifemax = u->hp = u->life;
        else
#endif
        u->lifemax = 0;
    } else {
        /* (0x21dc08: rank 0x77, the highest level in both of its halves) */
        unsigned int rank = MOD_IF(MOD_ON(HIGHER_AI) || MOD_ON(AGGRESSIVE_AI) || MOD_ON(VERY_HARD), us->def->rank, 119);
        int c;
        c = (int)(rank & 15) + (maindata.difficulty - 1) * 2;
        if (c < 0)
            c = 0;
        else if (c > 9)
            c = 9;
        u->a23 = c;
        u->a24 = rank >> 4;
        u->lifemax = u->life;
    }
    u->a36 = u->a3a = u->a38 = 640;
    ee_unit_matrix(&m);
    {
        float heading = u->desiredHeading;
        ee_vu0_rot_matrix_y(&m, &m, heading);
        u->heading = heading;
    }
    init_motion_table(u->motion, u->a28);
    InitItemResult(u);
    set_unit_kind(u, us->def->kind);
    type = (unsigned)(u->kind - 2) < 2;
    for (j = 1, u = &us->unit[1]; j < ACTORS_PER_GROUP; j++, u++, n--) {
        if (n > 0) {
            float x, z;
            u->visible = 1;
            u->dead = 0;
            u->desiredHeading = us->unit[us->leader].desiredHeading;
            sceVu0ApplyMatrix(&v, &m, &formation_data[type][j]);
            x = us->unit[us->leader].world.v[0] + v.v[0];
            u->dst[0] = x;
            z = us->unit[us->leader].world.v[2] + v.v[2];
            u->world.v[1] = -100000.0f;
            u->dst[1] = z;
            u->world.v[3] = 1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->def)->type == 4 || place) {
#else
            if (g->def->type == 4 || place) {
#endif
                u->world.v[0] = x;
                u->world.v[2] = z;
            } else {
                u->world.v[0] = g->x;
                u->world.v[2] = g->z;
            }
            u->cell[0] = g->from[0];
            u->cell[1] = g->from[1];
            u->block[0] = fptosi(u->world.v[0]) / 1000;
            u->block[1] = fptosi(u->world.v[2]) / 1000;
            u->index = j;
            u->action = 6;
            u->side = g->side;
            u->target = 9;
            u->enemy = 145;
            u->a20 = 4;
            u->a21 = 0;
            u->range = 1000000.0f;
            u->wait = 0;
            u->face = u->pitch = 0.0f;
            u->mode = us->unit[us->leader].mode;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_SLOT_SET(u->slot, DW2_SLOT(g->slot));
#else
            u->slot = g->slot;
#endif
            u->kills = 0;
            u->totalKills = 0;
            u->locus = locus;
            u->value = 0;
            u->a2a = unit_data_table[us->def->sub].speed;
            u->level = unit_data_table[us->def->sub].sub;
            if (us->unit[us->leader].action < 5) u->a2b = 0;
            else u->a2b = 255;
            u->a2c = 0;
            u->army = g->army;
            u->flags = g->flags;
            u->a2e = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (DW2_REL(g->def)->type == 0) {
#else
            if (g->def->type == 0) {
#endif
                int hp, lv;
                if (maindata.character == 13 && g->index < FIRST_RESERVED_GROUP) u->a27 = 3;
                else if (maindata.character == 27 && g->index < FIRST_RESERVED_GROUP) u->a27 = 12;
                /* (0x21dfac: colour 0 while the bodyguards wear a playable character's model: the table's entry
                   for the highest rank, which the BODYGUARD MODEL modification writes) */
                else u->a27 = MOD_IF(MOD_ON(GUARD_COLOR_FIX) && ((const u8 *)mem_lev_to)[10] < 0x1c,
                                     unit_data_table[us->def->sub].kind, 0);
                u->action = 5;
                u->attack = maindata.member.attack * 30 + 80;
                u->defense = maindata.member.defense * 30 + 80;
                lv = maindata.member.level * 10 + 150;
                hp = maindata.member.hp * 30 + lv;
                u->a25 = 127;
                u->lifemax = u->life = u->hpmax = u->hp = hp;
                u->a26 = mem_lev_to[maindata.member.level].attributes[0];
                u->a28 = mem_lev_to[maindata.member.skill].attributes[1];
                u->a23 = maindata.member.skill * 2 + 2;
                u->a24 = (u8)maindata.member.skill + 3;
            } else {
                int a, b, c, d, share;
                a = us->def->attack;
                c = a * a * a / 50000;
                u->attack = a - (c < 51 ? c : 50);
                b = us->def->defense;
                d = b * b * b / 50000;
                u->defense = b - (d < 51 ? d : 50);
                u->lifemax = u->life = us->def->hp * 2 / 3;
                share = rest / n;
                u->hpmax = u->hp = share;
                rest -= (short)share;
                u->a25 = unit_data_table[us->def->sub].attack;
                u->a26 = unit_data_table[us->def->sub].defense;
                u->a28 = unit_data_table[us->def->sub].level;
                u->a27 = unit_data_table[us->def->sub].kind;
                u->action = 6;
                {
                    /* (0x21e1b0) */
                    unsigned int rank = MOD_IF(MOD_ON(HIGHER_AI) || MOD_ON(AGGRESSIVE_AI), us->def->rank, 119);
                    int lv = (int)(rank & 15) + (maindata.difficulty - 1) * 2;
                    if (lv < 0)
                        lv = 0;
                    else if (lv > 9)
                        lv = 9;
                    u->a24 = rank >> 4;
                    u->a23 = lv;
                }
            }
            u->a2f = 0;
            u->a36 = u->a3a = u->a38 = 640;
            u->heading = u->desiredHeading;
            init_motion_table(u->motion, u->a28);
            InitItemResult(u);
            set_unit_kind(u, us->def->kind);
        } else {
            u->dead = 1;
            u->visible = 0;
            u->active = 0;
            u->index = j;
            u->side = g->side;
        }
    }
}
