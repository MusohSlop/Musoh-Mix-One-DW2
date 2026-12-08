#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */

#include "region.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
/* Europe (50 Hz): frame counts are x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif
typedef unsigned long long U64;

typedef union MotionStatus {
    U64 all;
    struct {
        unsigned int motion_flags;
        unsigned int upper_word;
    } words;
} MotionStatus;

typedef struct MotionInfo {
    unsigned char pad00[4];
    unsigned short flags;
    unsigned char pad06[4], frames, pad0b;
} MotionInfo;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char p[12];
    short hp;
    unsigned char p1[2];
    short max, charge;
    unsigned char index, p2, kind, action, source_unit, source_group, p3[4];
    unsigned char power, toughness, p4, flags, p5, skill, weapon, character;
    unsigned char p6[8], recovery, anger, p7[2];
    short timer;
    unsigned char p8[0x1c];
    float frame;
    unsigned char p9[28]; void *dw2_p70;
    MotionStatus *status;
    unsigned char p10[0]; void *dw2_p78;
    MotionInfo *motion_info;
    unsigned char p11[0]; void *dw2_p80; void *dw2_p84; void *dw2_p88;
    short motion;
    unsigned char p12[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p12_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_p12_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p12_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p12_1a0[68];
    unsigned int control;
    unsigned char p13[20]; void *dw2_p1fc; unsigned char dw2_p13_200[2];
    short age;
    unsigned char p14[24]; void *dw2_p21c; unsigned char dw2_p14_220[48];
} Unit;
#else
typedef struct Unit {
    unsigned char p[12];
    short hp;
    unsigned char p1[2];
    short max, charge;
    unsigned char index, p2, kind, action, source_unit, source_group, p3[4];
    unsigned char power, toughness, p4, flags, p5, skill, weapon, character;
    unsigned char p6[8], recovery, anger, p7[2];
    short timer;
    unsigned char p8[0x1c];
    float frame;
    unsigned char p9[0x20];
    MotionStatus *status;
    unsigned char p10[4];
    MotionInfo *motion_info;
    unsigned char p11[12];
    short motion;
    unsigned char p12[0x156];
    unsigned int control;
    unsigned char p13[0x1a];
    short age;
    unsigned char p14[0x4c];
} Unit;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    Unit unit[9];
    unsigned char side, leader;
    short index, enabled;
    unsigned char pad14d6[6];
    unsigned char *definition;
} Group;
#else
typedef struct Group {
    Unit unit[9];
    unsigned char side, leader;
    short index, enabled;
    unsigned char pad14d6[6];
    unsigned char *definition;
} Group;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main {
    unsigned char p[0x3e30];
    int dw2_player_off;             /* the player's Unit (DW2_MAIN_UNIT) */
} Main;
#else
typedef struct Main {
    unsigned char p[0x3e30];
    Unit *player;
} Main;
#endif

extern Group *unit_group;
extern unsigned short available_flag[2][8];
extern Main maindata;
extern int fptosi(float), rand(void);

static __inline__ int mounted(Unit *unit)
{
    if (!unit->index || MOD_AI_TYPE(unit->action) != 6)
        return 0;
    return 1;
}

static inline int Limit(int count, int value)
{
    return value < count ? value : count - 1;
}

int check_can_action(Unit *u)
{
    int can = 1;
    int n;
    Unit *source;

    if (u->kind == 4 && (u->status->words.motion_flags & 0x08000000) && u->motion == 124)
        u->control = 0;
    if (u->motion == 6 && u->frame < 0.0f) {
        u->control |= 0x4000;
        goto done;
    }
    if ((u->status->words.motion_flags & 1) && u->frame < 0.0f) {
        can = 0;
        goto done;
    }
    if ((u->status->words.motion_flags & 0xa640001fU) || u->motion >= 128) {
        if (!(u->status->words.motion_flags & 0x800))
            goto done;
    }
    can = 0;
    if ((u->status->words.motion_flags & 0x800) && u->index && MOD_AI_TYPE(u->action) == 6) {
        u->timer = 0;
        u->flags &= 0x8c;
    }
    if ((u->status->all & 0x400800ULL) == 0x400800ULL) {
        int horse = mounted(u);

        /* AGGRESSIVE AI (0x233bd0 to 0x233ce8): the counter Musou needs no anger, is anyone's who has a
           character, and comes the more often */
        if (MOD_PICK(AGGRESSIVE_AI, u->anger < 4, 0) || u->hp <= 0 || !(available_flag[horse][u->weapon] & 0x100) ||
            u->character >= MOD_PICK(AGGRESSIVE_AI, 28, 127) || fptosi(u->frame) / 8 != 1 || u->source_group >= 145 || u->source_unit >= 9)
            goto done;
        source = &unit_group[DW2_SLOT(u->source_group)].unit[u->source_unit];
        if ((source->status->words.motion_flags & 0x2000) && (source->motion < 128 || !(source->motion_info->flags & 8)))
            goto done;
        {
            int chance = rand() % 100;
            int factor = u->max * 100;

            if (chance < (u->anger - MOD_PICK(AGGRESSIVE_AI, 3, -1)) * u->skill * factor / (u->hp * 54) && u->charge >= u->max) {
                u->charge = u->max;
                u->control |= 0x1004;
            }
        }
    } else if (u->status->words.motion_flags & 0x40) {
        u->control = 0;
        if (u->age < 9) {
            if (u->toughness)
                {
                    n = (rand() % 20 + 40) * 10000 / (u->toughness * u->toughness);
                    u->recovery = Limit(256, n);
                }
            else
                u->recovery = 255;
        } else if (u->age >= u->recovery) {
            u->control = 0x401;
        }
    } else if (u->motion == 51) {
        u->control = 0;
        if (u->age < 9) {
            if (u->source_group < 145 && u->source_unit < 9) {
                source = &unit_group[DW2_SLOT(u->source_group)].unit[u->source_unit];
                if (u->toughness) {
                    int toughness = u->toughness;
                    int power = source->power;
                    n = power * (power * power * 3) / (toughness * toughness * toughness);
                    u->recovery = Limit(256, n);
                } else {
                    u->recovery = 255;
                }
            } else {
                u->recovery = 255;
            }
        } else if (u->age >= u->recovery * FR(60)) {
            u->control = 0x401;
        }
    } else if ((unsigned short)(u->motion - 17) < 6) {
        u->timer = 0;
    } else if ((unsigned short)(u->motion - 103) < 6) {
        if (fptosi(u->frame) < 9) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if (u->power)
                u->recovery = (DW2_MAIN_UNIT(Unit, maindata.dw2_player_off)->power * 80 / u->power + rand() % 50) / 10;
            else
                u->recovery = (DW2_MAIN_UNIT(Unit, maindata.dw2_player_off)->power * 80 + rand() % 50) / 10;
#else
            if (u->power)
                u->recovery = (maindata.player->power * 80 / u->power + rand() % 50) / 10;
            else
                u->recovery = (maindata.player->power * 80 + rand() % 50) / 10;
#endif
        }
        if (u->recovery && fptosi(u->frame) % u->recovery < 8)
            u->control |= 0x401;
    }
done:
    if ((u->motion == 54 || u->motion == 56) && MOD_AI_TYPE(u->action) < 4) {
        u->control |= 0x4000;
        u->flags |= 8;
    }
    return can;
}
