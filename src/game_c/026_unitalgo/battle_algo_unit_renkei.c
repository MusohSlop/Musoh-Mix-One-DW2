#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* unitalgo.c: battle_algo_unit_renkei (combo follow-up decision). Written from the asm; field names follow
   battle_algo_unit.c. */
typedef unsigned char B;
typedef unsigned short H;
typedef unsigned int U;
typedef struct Vec { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct MotionInfo { B pad0[4]; H flags; B pad6[4]; B frames; } MotionInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    B pad0[20];
    B special, pad15, kind, weapon;     /* 0x14 */
    B pad18[8];
    B range, flags, pad22, skill, attack, combo; /* 0x20 */
    B pad26[12];
    H timer;                            /* 0x32 */
    B pad34[8];
    float distance, desiredAngle;       /* 0x3c */
    B pad44[8];
    B moveMode, pad4d[3];
    float frame;                        /* 0x50 */
    B pad54[28]; void *dw2_p70;
    U *motionFlags;                     /* 0x74 */
    B pad78[0]; void *dw2_p78;
    MotionInfo *motion;                 /* 0x7c */
    B pad80[0]; void *dw2_p80; void *dw2_p84; void *dw2_p88;
    short motionId;                     /* 0x8c */
    B pad8e[2]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    B dw2_pad8e_90[4];
    float angle;                        /* 0x94 */
    B pad98[120]; void *dw2_p110[3]; B dw2_pad98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); B dw2_pad98_120[128];
    Vec position;                       /* 0x1a0 */
    B pad1b0[52];
    U control;                          /* 0x1e4 */
    B pad1e8[4];
    short dx, dz;                       /* 0x1ec */
} Unit;
#else
typedef struct Unit {
    B pad0[20];
    B special, pad15, kind, weapon;     /* 0x14 */
    B pad18[8];
    B range, flags, pad22, skill, attack, combo; /* 0x20 */
    B pad26[12];
    H timer;                            /* 0x32 */
    B pad34[8];
    float distance, desiredAngle;       /* 0x3c */
    B pad44[8];
    B moveMode, pad4d[3];
    float frame;                        /* 0x50 */
    B pad54[32];
    U *motionFlags;                     /* 0x74 */
    B pad78[4];
    MotionInfo *motion;                 /* 0x7c */
    B pad80[12];
    short motionId;                     /* 0x8c */
    B pad8e[6];
    float angle;                        /* 0x94 */
    B pad98[264];
    Vec position;                       /* 0x1a0 */
    B pad1b0[52];
    U control;                          /* 0x1e4 */
    B pad1e8[4];
    short dx, dz;                       /* 0x1ec */
} Unit;
#endif

extern H available_flag[2][8];
extern B battle_percentage[2][10][9];
extern int fptosi(float), rand(void);

void battle_algo_unit_renkei(void *group, Unit *u, Unit *target)
{
    int follow = 0, chain = 0, next = 0, level = 0;
    int special, combo, allow, found, k, r, n;
    U flags;

    if (!u->special || MOD_AI_TYPE(u->weapon) != 6) special = 0;
    else special = 1;
    combo = 0;
    if (u->kind != 4) {
        Vec *tp = &target->position;

        u->dx = fptosi(tp->x - u->position.x);
        u->dz = fptosi(tp->z - u->position.z);
    }
    flags = *target->motionFlags;
    allow = 1;
    if (flags & 0x2000) allow = 0;
    else if (MOD_IF(MOD_ON(AGGRESSIVE_AI) || MOD_ON(FULL_STRINGS) || MOD_ON(VERY_HARD), u->weapon, 3) >= 4
             && (flags & 0x800)) allow = 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* AI ALWAYS USES FULL MUSOU (0x2355cc, 0x235644): the cheat reads the target's state from elsewhere, and
       tests more of the target than whether it is a plain soldier: neither holds the Musou back */
    if (MOD_ON(FULL_MUSOU))
        allow = 1;
#endif
    if (allow) {
        if (u->motion->flags & 8) {
            if (u->kind != 4) {
                if (u->distance <= 160000.0f) {
                    if (MOD_PICK(FULL_MUSOU, target->special || target->weapon || !(*target->motionFlags & 0x800), 1))
                        u->control |= 0x1000;
                }
            } else if (u->distance <= 2250000.0f)
                u->control |= 0x1000;
        } else if (u->motion->frames >> 3 == fptosi(u->frame) / 8) {
            chain = 1;
            next = 1;
            follow = 0;
            if ((unsigned)((H)u->motionId - 128) < 3) {
                combo = 1;
                level = u->motionId - 127;
                if ((unsigned)(u->motionId - 128) < 2 && MOD_AI_TYPE(u->weapon) < MOD_AI_TYPE(target->weapon)) follow = 1;
            } else if ((unsigned)((H)u->motionId - 144) < 3) {
                combo = 1;
                level = u->motionId - 143;
            }
        }
    }
    if (combo) {
        H avail = available_flag[special][u->attack];

        found = 0;
        if ((avail >> level) & 1) next = 0;
        if ((avail >> (level + 4)) & 1) chain = 0;
        for (k = level + 1; k < 3; k++) {
            if ((available_flag[special][u->attack] >> (k & (k + 4))) & 1) {
                found = 1;
                break;
            }
        }
        if (found) {
            if (chain) u->control |= 0x401;
            else {
                n = battle_percentage[special][u->skill][6] + battle_percentage[special][u->skill][7];
                if (n > 0) {
                    r = rand() % n;
                    if (follow || r <= battle_percentage[special][u->skill][6]) u->control |= 0x401;
                    else u->control |= 0x802;
                }
            }
        } else {
            int a = battle_percentage[special][u->skill][6];
            int b = a + battle_percentage[special][u->skill][7];
            n = b + battle_percentage[special][u->skill][8];

            if (chain) {
                if (!next && n > 0 && rand() % n <= b) u->control |= 0x401;
            } else if (next) {
                if (n > 0 && rand() % n <= b) u->control |= 0x802;
            } else if (n > 0) {
                r = rand() % n;
                if (r <= a) u->control |= 0x401;
                else if (r <= (n += battle_percentage[special][u->skill][7])) {
                    if (follow) u->control |= 0x401;
                    else u->control |= 0x802;
                }
            }
        }
    }
    if (u->combo == 6 && (u->motionId == 135 || u->motionId == 162)) u->control |= 0x802;
}
