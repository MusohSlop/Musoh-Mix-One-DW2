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
typedef struct CcUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char pad00[8];
    CcInfo *info;               /* 0x08 */
    char pad0c[0]; void *dw2_pc[3];
    Frame *motion;           /* 0x18 */
    char pad1c[0]; void *dw2_p1c; char dw2_pad1c_20[6];
    signed char active;         /* 0x26 */
    char pad27[9]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_3b0[3760]; void *dw2_p1260[2]; char dw2_pad27_1268[8]; char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_1270[3760]; void *dw2_p2120[2]; char dw2_pad27_2128[8]; char dw2_a2130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad27_2130[24]; void *dw2_p2148; char dw2_pad27_214c[28]; void *dw2_p2168; char dw2_pad27_216c[28]; void *dw2_p2188; char dw2_pad27_218c[28]; void *dw2_p21a8; char dw2_pad27_21ac[20]; char dw2_a21c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c0[4]; char dw2_a21c4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad27_21c4[20];
    int kind;                   /* 0x21d8 */
    char pad21dc[4];
} CcUnit;                       /* 0x21e0 */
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

    unit = &gDData[DISP_SLOTS - 1];
    base = gDData;
    for (i = DISP_SLOTS - 1; i >= 0; i--, unit--) {
        Frame *motion;
        if (!unit->active) continue;
        if (load_motion(unit, &motion)) continue;
        if (motion->motion == 82 || motion->motion == 79 || motion->motion == 80
            || (unsigned short)(motion->motion - 103) < 7)
            continue;
        own[0] = motion->pivot_x;
        own[1] = motion->pivot_y;
        own[2] = motion->pivot_z;
        own[3] = motion->pivot_w;
        if (i >= DISP_UNITS || !unit->info->allied) count = DISP_UNITS;
        else count = DISP_SLOTS;
        target = &base[DISP_SLOTS - 1];
        for (; count > 0; count--, target--) {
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
                break;
            }
        }
    }
}
