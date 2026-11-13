/* unitalgo.c: battle_algo_unit_cavarly (mounted melee). Written from the asm; layout as battle_algo_unit_renkei.c. */
#include "ee_macros.h"
typedef unsigned char B;
typedef unsigned short H;
typedef unsigned int U;
typedef struct Vec { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct MotionInfo { B pad0[4]; H flags; B pad6[4]; B frames; } MotionInfo;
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

void battle_algo_unit_cavarly(void *group, Unit *u, void *obstacles, Unit *target)
{
    float delta, wrapped, s, c, angle;
    Vec probe;
    Vec *tp;
    B flags;
    int keep, mask;

    set_now_range(u);
    delta = u->desiredAngle - u->angle;
    if (delta > PI_F) wrapped = delta - PI2_F;
    else {
        wrapped = delta;
        if (delta <= -PI_F) wrapped = delta + PI2_F;
    }
    delta = wrapped;
    flags = u->flags;
    if (flags & 2) {
        if (!u->timer) u->flags = flags & 0xfd;
        else {
            int timer = u->timer - 8;
            u->timer = timer < 0 ? 0 : timer;
        }
        return;
    }
    if (u->motionId >= 128) {
        if (flags & 4) {
            if (sdk_abs(delta) < 1.3962634801864624f) rotate_to_target_cavarly(u, &target->position);
            else {
                u->dx = tmp_key_x;
                u->dz = tmp_key_y;
                ee_vu0_sincos(u->angle, &s, &c);
                if (!u->dx && !u->dz) {
                    u->dx = fptosi(s * 127.0f);
                    u->dz = fptosi(c * 127.0f);
                }
                mask = u->moveMode == 1 ? 46 : 30;
                probe.x = u->position.x + s * 100.0f;
                probe.y = u->position.y;
                probe.z = u->position.z + c * 100.0f;
                probe.w = u->position.w;
                if (CollisionDetectUnitLine(&u->position, &probe, 0) & mask) {
                    u->dx = 0;
                    u->dz = 0;
                }
            }
            battle_algo_unit_renkei(group, u, target);
        } else if (u->range < 2) battle_algo_unit_renkei(group, u, target);
        return;
    }
    if (u->range < 4 && sdk_abs(delta) > 2.356194496154785f) {
        keep = 1;
        u->dx = tmp_key_x;
        u->dz = tmp_key_y;
        ee_vu0_sincos(u->angle, &s, &c);
        if (!u->dx && !u->dz) {
            u->dx = fptosi(s * 127.0f);
            u->dz = fptosi(c * 127.0f);
        }
        mask = u->moveMode == 1 ? 46 : 30;
        probe.x = u->position.x + s * 100.0f;
        probe.y = u->position.y;
        probe.z = u->position.z + c * 100.0f;
        probe.w = u->position.w;
        if (CollisionDetectUnitLine(&u->position, &probe, 0) & mask) {
            u->dx = 0;
            keep = 0;
            u->dz = 0;
        }
        if (!keep) {
            ee_vu0_sincos(u->angle + PI_F, &s, &c);
            u->dx = fptosi(s * 127.0f);
            u->dz = fptosi(c * 127.0f);
        }
        return;
    }
    if (u->range == 4) {
        battle_algo_unit_range_over_cavarly(group, u, target);
        return;
    }
    tp = &target->position;
    if (check_obstacle_unit(u, obstacles, tp)) {
        if (u->kind != 2 && u->kind != 3) {
            if (u->range < 3 || (u->special && u->weapon == 6)) u->control |= 0x14000;
            else u->control |= 0x4000;
        } else if (u->range < 2) u->control |= 0x14000;
        else u->control |= 0x4000;
        if (!get_direction(&angle, &u->position, tp)) {
            u->flags |= 0x80;
            u->desiredAngle = angle;
        }
        shift_move_90_same_dir(u);
        return;
    }
    if (u->range == 3) {
        int special, allow;
        U mflags;

        if (!u->special || u->weapon != 6) special = 0;
        else special = 1;
        rotate_to_target_cavarly(u, tp);
        mflags = *target->motionFlags;
        allow = 1;
        if (mflags & 0x2000) allow = 0;
        else if (u->weapon >= 4 && (mflags & 0x800)) allow = 0;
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
            rotate_to_target_cavarly(u, tp);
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
