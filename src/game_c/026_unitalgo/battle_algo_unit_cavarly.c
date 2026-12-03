#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
/* unitalgo.c: battle_algo_unit_cavarly (mounted melee). Written from the asm; layout as battle_algo_unit_renkei.c. */
#include "ee_macros.h"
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
extern short tmp_key_x, tmp_key_y;
extern int fptosi(float), rand(void);
extern int check_obstacle_unit(Unit *, void *, Vec *), get_direction(float *, Vec *, Vec *);
extern int CollisionDetectUnitLine(Vec *, Vec *, int);
extern void set_now_range(Unit *), shift_move_90_same_dir(Unit *), rotate_to_target_cavarly(Unit *, Vec *);
extern void battle_algo_unit_renkei(void *, Unit *, Unit *), battle_algo_unit_range_over_cavarly(void *, Unit *, Unit *);
extern void battle_algo_unit_range1_cavarly_attack(void *, Unit *, Unit *);

#define PI_F 3.1415927410125732f
#define PI2_F 6.2831854820251465f

static __inline__ void SetDir(Unit *u, float s, float c)
{
    u->dx = fptosi(s * 127.0f);
    u->dz = fptosi(c * 127.0f);
}

static __inline__ int KeyMove(Unit *u)
{
    float s, c;
    Vec probe;
    int mask, keep;

    keep = 1;
    u->dx = tmp_key_x;
    u->dz = tmp_key_y;
    ee_vu0_sincos(u->angle, &s, &c);
    if (!u->dx && !u->dz) {
        SetDir(u, s, c);
    }
    mask = u->moveMode == 1 ? 46 : 30;
    probe.x = u->position.x + s * 100.0f;
    probe.y = u->position.y;
    probe.z = u->position.z + c * 100.0f;
    probe.w = u->position.w;
    mask &= CollisionDetectUnitLine(&u->position, &probe, 0);
    if (mask) {
        u->dx = 0;
        keep = 0;
        u->dz = 0;
    }
    return keep;
}

void battle_algo_unit_cavarly(void *group, Unit *u, void *obstacles, Unit *target)
{
    float delta, wrapped, s, c, angle;

    set_now_range(u);
    delta = u->desiredAngle - u->angle;
    if (delta > PI_F) wrapped = delta - PI2_F;
    else {
        wrapped = delta;
        if (delta <= -PI_F) wrapped = delta + PI2_F;
    }
    delta = wrapped;
    if (u->flags & 2) {
        if (!u->timer) u->flags &= 0xfd;
        else {
            int timer = u->timer - 8;
            u->timer = timer < 0 ? 0 : timer;
        }
        return;
    }
    if (u->motionId >= 128) {
        if (u->flags & 4) {
            if (sdk_abs(delta) < 1.3962634801864624f) rotate_to_target_cavarly(u, &target->position);
            else KeyMove(u);
            battle_algo_unit_renkei(group, u, target);
        } else if (u->range < 2) battle_algo_unit_renkei(group, u, target);
        return;
    }
    if (u->range < 4 && sdk_abs(delta) > 2.356194496154785f) {
        if (!KeyMove(u)) {
            ee_vu0_sincos(u->angle + PI_F, &s, &c);
            SetDir(u, s, c);
        }
        return;
    }
    if (u->range == 4) {
        battle_algo_unit_range_over_cavarly(group, u, target);
        return;
    }
    if (check_obstacle_unit(u, obstacles, &target->position)) {
        if (u->kind != 2 && u->kind != 3) {
            if (u->range < 3 || (u->special && MOD_AI_TYPE(u->weapon) == 6)) u->control |= 0x14000;
            else u->control |= 0x4000;
        } else if (u->range < 2) u->control |= 0x14000;
        else u->control |= 0x4000;
        if (!get_direction(&angle, &u->position, &target->position)) {
            u->flags |= 0x80;
            u->desiredAngle = angle;
        }
        shift_move_90_same_dir(u);
        return;
    }
    if (u->range == 3) {
        int special, allow;
        U mflags;

        if (!u->special || MOD_AI_TYPE(u->weapon) != 6) special = 0;
        else special = 1;
        rotate_to_target_cavarly(u, &target->position);
        mflags = *target->motionFlags;
        allow = 1;
        if (mflags & 0x2000) allow = 0;
        else if (MOD_AI_TYPE(u->weapon) >= 4 && (mflags & 0x800)) allow = 0;
        if (allow && !(u->flags & 1) && (available_flag[special][u->attack] & 0x200) && u->distance < 360000.0f) {
            u->flags |= 1;
            if (!(rand() & 1)) {
                u->control |= 0x401;
                u->flags |= 4;
            }
        }
        return;
    }
    if (u->range < 3) {
        if (sdk_abs(delta) < 0.7853981852531433f) {
            rotate_to_target_cavarly(u, &target->position);
            return;
        }
        if (!u->timer) {
            battle_algo_unit_range1_cavarly_attack(group, u, target);
            if (u->flags & 1) {
                u->flags |= 2;
                u->control ^= 0x14000;
            } else u->flags &= 0xfd;
        } else {
            int timer = u->timer - 8;
            u->control |= 0x4000;
            u->timer = timer < 0 ? 0 : timer;
        }
    }
}
