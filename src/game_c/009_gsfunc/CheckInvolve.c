#include "frame_parity.h"
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "region.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */
/* Europe runs at 50 Hz: per-frame speeds, steps and the motion thresholds tied to them are the US value
   times 1.2 (folded in single precision: 14.0f * 1.2f is 16.8f's 0x41866667). */
#ifndef PAL_SCALE
#if DW2_PAL
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif
#endif

/* CheckInvolve: (1) while the player's unit runs its sweeping attack (motion flags 0x420 set,
   frame >= 14) every enemy officer within 100 is knocked away (damage gAtkDataInvolve scaled
   by level, motion 37, thrown to +-30 degrees of the sweep); (2) a rider in motion 7 tramples
   the units in front of its horse: weaker units are hit with gAtkDataHorse/gAtkDataHorse2,
   otherwise the rider is stopped (motions 9 and 91). */
typedef float IvVec[4] __attribute__((aligned(16)));
typedef unsigned long long IvU64;

#define IV_PI 3.1415927f

typedef struct IvInfo {
    char pad00[0x15];
    unsigned char team;         /* 0x15 */
    char pad16;
    unsigned char side;         /* 0x17 */
    char pad18[6];
    unsigned char level;        /* 0x1e */
    unsigned char rank;         /* 0x1f */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    char pad20[(__SIZEOF_POINTER__ == 8 ? 0x230 : 0x1f0) - 0x20];   /* (64-bit: a horse's rider at 0x230, 034_horse.h) */
#else
    char pad20[0x1f0 - 0x20];
#endif
    struct IvInfo *rider;       /* 0x1f0 */
} IvInfo;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct IvMotion { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad00[0x0c];
    float angle;                /* 0x0c */
    float frame;                /* 0x10 */
    float speed;                /* 0x14 */
    char pad18[8]; void *dw2_p20;
    IvU64 *flags;               /* 0x24 */
    char pad28[0]; void *dw2_p28[4];
    __INTPTR_TYPE__ busy;       /* 0x38: the rider (a pointer, pointer-sized on the PC) */
    short kind;                 /* 0x3c */
    char pad3e[2]; char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad3e_40[4];
    float direction;            /* 0x44 */
    char pad48[120]; void *dw2_pc0[3]; char dw2_pad48_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad48_d0[128];
    char dw2_a150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); IvVec position;             /* 0x150 */
} IvMotion;
#else
typedef struct IvMotion {
    char pad00[0x0c];
    float angle;                /* 0x0c */
    float frame;                /* 0x10 */
    float speed;                /* 0x14 */
    char pad18[0x0c];
    IvU64 *flags;               /* 0x24 */
    char pad28[0x10];
    int busy;                   /* 0x38 */
    short kind;                 /* 0x3c */
    char pad3e[6];
    float direction;            /* 0x44 */
    char pad48[0x150 - 0x48];
    IvVec position;             /* 0x150 */
} IvMotion;
#endif

typedef struct IvCoord {
    char pad00[0x80];
    float (*world[2])[4];       /* 0x80 */
} IvCoord;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct IvUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad00[8];
    IvInfo *info;               /* 0x08 */
    IvCoord *coords;            /* 0x0c */
    char pad10[0]; void *dw2_p10[2];
    IvMotion *motion;           /* 0x18 */
    char pad1c[0]; void *dw2_p1c; char dw2_pad1c_20[6];
    signed char active;         /* 0x26 */
    char pad27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_3b0[3760]; void *dw2_p1260[2]; char dw2_pad27_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_1270[3760]; void *dw2_p2120[2]; char dw2_pad27_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_2130[24]; void *dw2_p2148; char dw2_pad27_214c[28]; void *dw2_p2168; char dw2_pad27_216c[28]; void *dw2_p2188; char dw2_pad27_218c[28]; void *dw2_p21a8; char dw2_pad27_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c4[28];
} IvUnit;
#else
typedef struct IvUnit {
    char pad00[8];
    IvInfo *info;               /* 0x08 */
    IvCoord *coords;            /* 0x0c */
    char pad10[8];
    IvMotion *motion;           /* 0x18 */
    char pad1c[0x0a];
    signed char active;         /* 0x26 */
    char pad27[0x21e0 - 0x27];
} IvUnit;
#endif

typedef struct IvPlayer {
    char pad00[0x20];
    IvInfo *info;               /* 0x20 */
} IvPlayer;

typedef struct IvAttack {
    char pad00[0x1c];
    union { int value; } power; /* 0x1c; FAKEMATCH: one-member union gives the store alias set 0 */
} IvAttack;

extern IvUnit *gDData;
extern IvPlayer gPlayerData;
extern IvAttack gAtkDataHorse, gAtkDataHorse2, gAtkDataInvolve;
extern void set_damage2(IvInfo *source, IvInfo *target, IvAttack *attack);
extern void set_motion(float blend, int motion, void *frame);
extern void msSeOn3D(unsigned int, unsigned int, unsigned char, float *);
extern int rand(void);

#define IV_WRAP(dst, src) \
    if ((src) > IV_PI) (dst) = (src) - 2.0f * IV_PI; \
    else { (dst) = (src); if ((dst) <= -IV_PI) (dst) += 2.0f * IV_PI; }

#define IV_FRAME (DW2_FRAME_PARITY)

static __inline__ float iv_wrap(float angle)
{
    if (angle > IV_PI) angle -= 2.0f * IV_PI;
    else if (angle <= -IV_PI) angle += 2.0f * IV_PI;
    return angle;
}

static __inline__ void iv_wrap_set(IvMotion *dst, float angle)
{
    if (angle > IV_PI) angle -= 2.0f * IV_PI;
    else if (angle <= -IV_PI) angle += 2.0f * IV_PI;
    dst->angle = angle;
}

void CheckInvolve(void)
{
    IvVec own, other, delta;
    IvUnit *unit, *target;
    IvInfo *info;
    float (*m)[4];
    float w, d, angle, turn, distance, r, s, c, x, z, y;
    int i, j;

    unit = gDData;
    for (i = 0; i < DISP_UNITS; i++, unit++) {
        if (!unit->active) continue;
        if ((*unit->motion->flags & 0x420) != 0x420) continue;
        if (unit->motion->frame < PAL_SCALE(14.0f)) continue;
        m = unit->coords->world[IV_FRAME ^ 1];
        own[0] = m[3][0];
        own[1] = m[3][1];
        own[2] = m[3][2];
        target = &gDData[DISP_UNITS - 1];
        /* PLAYER CAN BE KNOCKED DOWN (0x2109e0): the player's own body, the first of the list, is asked too */
        for (j = DISP_UNITS - 1; j > MOD_PICK(PLAYER_KNOCKDOWN, 0, -1); j--, target--) {
            if (i == j) continue;
            if (!target->active) continue;
            if (*(int *)target->motion->flags & 0x2420) continue;
            if (!target->info->rank) continue;
            {
                float (*tm)[4];
            tm = target->coords->world[IV_FRAME ^ 1];
            other[0] = tm[3][0];
            other[1] = y = tm[3][1];
            other[2] = tm[3][2];
            }
            d = ee_vu0_dist2d(own, other);
            if (d <= 100.0f && ee_fabs_mask(own[1] - y) <= 160.0f) {
                gAtkDataInvolve.power.value = gPlayerData.info->level * 10 * gPlayerData.info->level
                    / target->info->rank / target->info->rank;
                set_damage2(unit->info, target->info, &gAtkDataInvolve);
                set_motion(0.0f, 37, target->motion);
                ee_vsub_xyzw(delta, own, other);
                angle = ee_vu0_atan2(delta[0], delta[2]);
                angle = -angle;
                w = angle - unit->motion->angle;
                IV_WRAP(turn, w);
                angle = turn;
                if (angle > IV_PI / 6.0f) angle = IV_PI / 6.0f;
                else if (angle < -IV_PI / 6.0f) angle = -IV_PI / 6.0f;
                target->motion->angle = unit->motion->angle + angle;
                target->motion->speed = PAL_SCALE(8.0f);
                target->motion->frame = unit->motion->frame * 0.75f;
            }
        }
    }

    unit = &gDData[DISP_UNITS];
    for (i = 0; i < DISP_UNITS; i++, unit++) {
        if (!unit->active) continue;
        info = unit->info;
        if (!info->rider) continue;
        if (unit->motion->kind != 7) continue;
        m = unit->coords->world[IV_FRAME ^ 1];
        own[0] = m[3][0];
        own[1] = m[3][1];
        own[2] = m[3][2];
        target = &gDData[DISP_UNITS - 1];
        for (j = DISP_UNITS - 1; j >= 0; j--, target--) {
            IvMotion *motion;
            if (!target->active) continue;
            {
                int busy = target->motion->busy;
                motion = target->motion;
                if (busy) continue;
            }
            if (*(int *)motion->flags & 0x420) continue;
            {
                float (*tm)[4];
            tm = target->coords->world[IV_FRAME ^ 1];
            other[0] = tm[3][0];
            other[1] = tm[3][1];
            other[2] = tm[3][2];
            }
            ee_vsub_xyzw(delta, other, own);
            angle = ee_vu0_atan2(delta[0], delta[2]);
            angle = iv_wrap(angle - unit->motion->direction);
            if (ee_fabs_mask(angle) < IV_PI / 2.0f) r = 140.0f;
            else r = 70.0f;
            ee_vu0_sincos(angle, &s, &c);
            x = c * r;
            z = s * 30.0f;
            r = ee_vu0_sqrt(x * x + z * z);
            distance = r + 50.0f + 20.0f;
            d = ee_vu0_dist2d(own, other);
            if (d <= distance && ee_fabs_mask(own[1] - other[1]) <= 160.0f) {
                if ((*motion->flags & 0x2040) != 0x2000
                    && target->info->rank < info->rider->level * 7 / 10) {
                    if (target->info->team == info->rider->team) {
                        set_damage2(info->rider, target->info, &gAtkDataHorse2);
                        if (angle >= 0.0f)
                            iv_wrap_set(target->motion, unit->motion->direction + IV_PI / 2.0f);
                        else
                            iv_wrap_set(target->motion, unit->motion->direction - IV_PI / 2.0f);
                    } else {
                        int side;
                        set_damage2(info->rider, target->info, &gAtkDataHorse);
                        side = target->info->side != 0;
                        msSeOn3D(side, 11, (unsigned char)(rand() % 4 + 58), target->motion->position);
                    }
                    continue;
                }
                if (angle >= -IV_PI / 6.0f && angle <= IV_PI / 6.0f) {
                    set_motion(0.0f, 9, unit->motion);
                    set_motion(0.0f, 91, (char *)info->rider + 0x50);
                    break;
                }
            }
        }
    }
}
