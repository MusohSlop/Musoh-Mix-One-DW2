#include "ee_macros.h"

/* check_chara_coregion: keep characters from overlapping.  Each living character (55..0) is
   tested against the others (all 56 for an ally with the flag set, else the enemy half 55..28);
   the collision radius of a "fixed" character (0x21d8 == 1) is an ellipse 70/140 x 30 around its
   facing, otherwise 50.  On contact the character is pushed out along the separation vector. */
typedef float CVec[4] __attribute__((aligned(16)));

#define CC_PI 3.1415927f
#define CC_MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct CcMotion {
    char pad00[0x38];
    int busy;                   /* 0x38 */
    short motion;               /* 0x3c */
    char pad3e[6];
    float direction;            /* 0x44 */
    char pad48[8];
    float x;                    /* 0x50 */
    float y;                    /* 0x54 */
    float z;                    /* 0x58 */
    char pad5c[0x150 - 0x5c];
    CVec position;              /* 0x150 */
} CcMotion;

typedef struct CcInfo {
    char pad00[0x17];
    unsigned char allied;       /* 0x17 */
} CcInfo;

typedef struct CcUnit {
    char pad00[8];
    CcInfo *info;               /* 0x08 */
    char pad0c[0x0c];
    CcMotion *motion;           /* 0x18 */
    char pad1c[0x0a];
    signed char active;         /* 0x26 */
    char pad27[0x21d8 - 0x27];
    int fixed;                  /* 0x21d8 */
    char pad21dc[4];
} CcUnit;                       /* 0x21e0 */

extern CcUnit *gDData;

static inline int load_motion(CcUnit *unit, CcMotion **out) { CcMotion *m = unit->motion; int busy = m->busy; *out = m; return busy; }
void check_chara_coregion(void)
{
    CVec own, other, delta;
    CcUnit *base, *unit, *target;
    CcMotion *opponent;
    float angle = 0.0f;
    float range, own_radius, other_radius, distance, push, a, d, s, c, r, x, z;
    int i, count, own_fixed, other_fixed;

    unit = &gDData[55];
    base = gDData;
    for (i = 55; i >= 0; i--, unit--) {
        CcMotion *motion;
        if (!unit->active) continue;
        opponent = unit->motion;
        if (opponent->busy) continue;
        if (opponent->motion == 82 || opponent->motion == 79 || opponent->motion == 80
            || (unsigned short)(opponent->motion - 103) < 7)
            continue;
        own[0] = opponent->position[0];
        own[1] = opponent->position[1];
        own[2] = opponent->position[2];
        own[3] = opponent->position[3];
        if (i >= 28 || !unit->info->allied) count = 28;
        else count = 56;
        target = &base[55];
        for (; count > 0; count--, target--) {
            motion = unit->motion;
            if (unit == target) continue;
            if (!target->active) continue;
            if (load_motion(target, &opponent)) continue;
            if (count >= 28 && motion->motion == 82) continue;
            other[0] = opponent->position[0];
            other[1] = opponent->position[1];
            other[2] = opponent->position[2];
            other[3] = opponent->position[3];
            ee_vsub_xyzw(delta, own, other);
            own_fixed = unit->fixed;
            other_fixed = target->fixed;
            if (own_fixed == 1 || other_fixed == 1) {
                angle = ee_vu0_atan2(delta[0], delta[2]);
                range = 120.0f;
            } else {
                range = 160.0f;
            }
            if (own_fixed == 1) {
                a = angle + CC_PI - motion->direction;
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
            if (other_fixed == 1) {
                d = angle - opponent->direction;
                if (d > CC_PI) a = d - 2.0f * CC_PI;
                else {
                    a = d;
                    if (a <= -CC_PI) a += 2.0f * CC_PI;
                }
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
                motion->position[0] += delta[0];
                motion->position[2] += delta[2];
                break;
            }
        }
    }
}
