#include "021_frame.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */

/* check_chara_coregion: keep characters from overlapping.  Each living character (55..0) is
   tested against the others (all 56 for an ally with the flag set, else the enemy half 55..28);
   the collision radius of a "fixed" character (0x21d8 == 1) is an ellipse 70/140 x 30 around its
   facing, otherwise 50.  On contact the character is pushed out along the separation vector. */
typedef float CVec[4] __attribute__((aligned(16)));

#define CC_PI 3.1415927f
#define CC_MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct CcInfo {
    char pad00[0x17];
    unsigned char allied;       /* 0x17 */
} CcInfo;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct CcUnit {
    char pad00[8];
    CcInfo *info;
    void *coord, *packet[2];
    Frame *motion;
    void *model;
    char pad20[6];
    signed char active;
    char pad27[9];
    Dw2DisplayGeometry geometry;
    Dw2DisplayMotionBlock face_motion;
    unsigned char pad21c4[0x21d8 - 0x21c4];
    int kind;
    char pad21dc[4];
} CcUnit;
DW2_DISPLAY_STRIDE(CcUnit, CcUnit);
DW2_DISPLAY_CHECK(CcUnitKind, DW2_DISPLAY_AT(CcUnit, kind, 0x21d8, 0x223c));
#else
typedef struct CcUnit {
    char pad00[8];
    CcInfo *info;               /* 0x08 */
    char pad0c[0x0c];
    Frame *motion;           /* 0x18 */
    char pad1c[0x0a];
    signed char active;         /* 0x26 */
    char pad27[0x21d8 - 0x27];
    int kind;                   /* 0x21d8 */
    char pad21dc[4];
} CcUnit;                       /* 0x21e0 */
#endif

extern CcUnit *gDData;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_CONTACTS)
#define CC_INDEXED
/* One bit per active slot without a rider, in the original descending order.
   Two ordinary bodies can touch only inside 100 units on both axes. In
   128-unit cells this leaves the same cell and its two neighbours. Folding
   cell numbers modulo 32 can only add candidates. Directional shapes always
   take the full test, as do coordinates outside the conversion range. */
typedef unsigned long long CcBits;
typedef struct {
    CcBits x[32], z[32], all, special;
} CcGroup;

static inline int cc_cell(float x)
{
    if (!(x >= -16777216.0f && x <= 16777216.0f)) return -1;
    return (int)(x * (1.0f / 128.0f)) & 31;
}

static inline void cc_insert(CcGroup *g, int k, const CcUnit *u)
{
    int x = cc_cell(u->motion->pivot_x), z = cc_cell(u->motion->pivot_z);
    CcBits bit = 1ull << (k & 63);
    g->all |= bit;
    if (u->kind == 1 || x < 0 || z < 0)
        g->special |= bit;
    else {
        g->x[x] |= bit;
        g->z[z] |= bit;
    }
}

static inline CcBits cc_near(const CcBits *axis, int cell)
{
    return axis[(cell + 31) & 31] | axis[cell] | axis[(cell + 1) & 31];
}
#endif

static inline Frame *load_motion(CcUnit *unit, Frame **out)
{
    Frame *motion = unit->motion;
    Frame *rider = motion->rider;
    *out = motion;
    return rider;
}

static inline float wrap_relative_angle(float delta)
{
    float angle;
    if (delta > CC_PI)
        angle = delta - 2.0f * CC_PI;
    else {
        angle = delta;
        if (angle <= -CC_PI)
            angle += 2.0f * CC_PI;
    }
    return angle;
}

void check_chara_coregion(void)
{
    CVec own, other, delta;
    CcUnit *base, *unit, *target;
    Frame *opponent;
    float angle = 0.0f;
    float range, own_radius, other_radius, distance, push, a, s, c, r, x, z;
    int i, count, own_kind, other_kind;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* Only positions change here. Keep the original descending slot order and
       read the live motion at contact time, including earlier pushes this tick. */
    unsigned short live[DISP_UNITS_MAX * 2];
    int len = 0, low, k;
#ifdef CC_INDEXED
    CcGroup groups[(DISP_UNITS_MAX * 2 + 63) / 64];
    unsigned short head[512] = {0}, link[DISP_UNITS_MAX * 2];
    int pos, upper = 0;
    base = gDData;
    for (i = DISP_SLOTS - 1; i >= 0; --i) {
        unsigned int hash;
        unit = &base[i];
        if (!unit->active || unit->motion->rider) continue;
        if (!(len & 63)) __builtin_memset(&groups[len / 64], 0, sizeof *groups);
        cc_insert(&groups[len / 64], len, unit);
        hash = ((__UINTPTR_TYPE__)unit->motion >> 5) & 511;
        link[len] = head[hash];
        head[hash] = len + 1;
        live[len++] = (unsigned short)i;
        if (i >= DISP_UNITS) upper = len;
    }
    for (pos = 0; pos < len; ++pos) {
        Frame *motion;
        int cx, cz, start, end;
        CcBits pending = 0;
        i = live[pos];
        unit = &base[i];
        motion = unit->motion;
#else
    for (k = DISP_SLOTS - 1; k >= 0; --k)
        if (gDData[k].active)
            live[len++] = (unsigned short)k;
#endif
#endif
#ifndef CC_INDEXED
    unit = &gDData[DISP_SLOTS - 1];
    base = gDData;
    for (i = DISP_SLOTS - 1; i >= 0; i--, unit--) {
        Frame *motion;
        if (!unit->active) continue;
        if (load_motion(unit, &motion)) continue;
#endif
        if (motion->motion == 82 || motion->motion == 79 || motion->motion == 80
            || (unsigned short)(motion->motion - 103) < 7)
            continue;
        own[0] = motion->pivot_x;
        own[1] = motion->pivot_y;
        own[2] = motion->pivot_z;
        own[3] = motion->pivot_w;
        if (i >= DISP_UNITS || !unit->info->allied) count = DISP_UNITS;
        else count = DISP_SLOTS;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        low = DISP_SLOTS - count;
#ifdef CC_INDEXED
        cx = cc_cell(own[0]);
        cz = cc_cell(own[2]);
        end = low ? upper : len;
        start = 0;
        for (;;) {
            while (!pending && start < end) {
                const CcGroup *g = &groups[start / 64];
                pending = unit->kind == 1 || cx < 0 || cz < 0 ? g->all :
                          g->special | (cc_near(g->x, cx) & cc_near(g->z, cz));
                start += 64;
            }
            if (!pending) break;
            k = start - 64 + __builtin_ctzll(pending);
            if (k >= end) break;
            pending &= pending - 1;
#else
        for (k = 0; k < len && live[k] >= low; ++k) {
#endif
            target = &base[live[k]];
            count = live[k] - low + 1;
#else
        target = &base[DISP_SLOTS - 1];
        for (; count > 0; count--, target--) {
#endif
            if (unit == target) continue;
            /* FAKEMATCH: own_kind doubles as the active-flag scratch; the second set drops the sched1
               birth boost on the own-kind load and its extra refs win v0 over the const 1 in global-alloc */
            own_kind = target->active;
            if (!own_kind) continue;
            if (load_motion(target, &opponent)) continue;
            if (count >= DISP_UNITS && motion->motion == 82) continue;
            other[0] = opponent->pivot_x;
            other[1] = opponent->pivot_y;
            other[2] = opponent->pivot_z;
            other[3] = opponent->pivot_w;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* Same strict radius test as below for two radius-50 circles.
               The directional shapes still take the full path. */
            if (unit->kind != 1 && target->kind != 1 &&
                (ee_fabs_mask(own[0] - other[0]) > 100.0f ||
                 ee_fabs_mask(own[2] - other[2]) > 100.0f))
                continue;
#endif
            ee_vsub_xyzw(delta, own, other);
            own_kind = unit->kind;
            other_kind = target->kind;
            if (own_kind == 1 || other_kind == 1) {
                angle = ee_vu0_atan2(delta[0], delta[2]);
                range = 120.0f;
            } else {
                range = 160.0f;
            }
            if (own_kind == 1) {
                a = angle + CC_PI - motion->angle;
                if (a > CC_PI) a -= 2.0f * CC_PI;
                else if (a <= -CC_PI) a += 2.0f * CC_PI;
                if (ee_fabs_mask(a) < CC_PI / 2.0f) r = 140.0f;
                else r = 70.0f;
                ee_vu0_sincos(a, &s, &c);
                x = c * r;
                z = s * 30.0f;
                own_radius = ee_vu0_sqrt(x * x + z * z);
            } else {
                own_radius = 50.0f;
            }
            /* FAKEMATCH: (count < 27) & 2 is always 0, but only combine (nonzero bits) folds it, after flow
               has counted the dead arm as a second set of other_kind; that drops the sched1 birth boost on
               the other-kind load, so it issues after &other and reorg puts it in the beq delay slot */
            {
                int never = count < 27;
                if (never & 2)
                    other_kind = 0;
            }
            if (other_kind == 1) {
                a = wrap_relative_angle(angle - opponent->angle);
                if (ee_fabs_mask(a) < CC_PI / 2.0f) r = 140.0f;
                else r = 70.0f;
                ee_vu0_sincos(a, &s, &c);
                x = c * r;
                z = s * 30.0f;
                other_radius = ee_vu0_sqrt(x * x + z * z);
            } else {
                other_radius = 50.0f;
            }
            if (ee_fabs_mask(own[0] - other[0]) > own_radius + other_radius) continue;
            if (ee_fabs_mask(own[2] - other[2]) > own_radius + other_radius) continue;
            distance = ee_vu0_dist2d(own, other);
            if (distance <= own_radius + other_radius && ee_fabs_mask(own[1] - other[1]) <= range) {
                push = CC_MIN(own_radius + other_radius - distance, 49.0f);
                if (distance == 0.0f) {
                    delta[0] = push;
                    delta[2] = 0.0f;
                } else {
                    delta[0] = ee_div_s(push * delta[0], distance);
                    delta[2] = ee_div_s(push * delta[2], distance);
                }
                motion->x += delta[0];
                motion->z += delta[2];
                motion->pivot_x += delta[0];
                motion->pivot_z += delta[2];
#ifdef CC_INDEXED
                /* A later unit must see this push immediately. Register the
                   new cells for every slot sharing the motion. Old bits are
                   harmless since the final test reads the live position. */
                if (cx != cc_cell(motion->pivot_x) || cz != cc_cell(motion->pivot_z)) {
                    int j = head[((__UINTPTR_TYPE__)motion >> 5) & 511];
                    for (; j; j = link[j - 1]) {
                        const CcUnit *u = &base[live[j - 1]];
                        if (u->motion == motion)
                            cc_insert(&groups[(j - 1) / 64], j - 1, u);
                    }
                }
#endif
                break;
            }
        }
    }
}
