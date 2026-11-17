#include "ee_macros.h"

typedef struct __attribute__((aligned(16))) HVec { float x, y, z, w; } HVec;
typedef struct HRider {
    unsigned char pad0[0x17];
    unsigned char mounted;
    unsigned char pad18[0x90 - 0x18];
    HVec rot;
    HVec pos;
    unsigned char pad_b0[0x8c + 0x50 - 0xb0 + 0x100];
} HRider;
/* rider fields used: +0x17 (u8), +0x8c (short state), +0x90 rot, +0xa0 pos, +0x1a0 old pos */
typedef struct RHorse {
    unsigned char pad0[0x24];
    int *flags;
    unsigned char pad28[0x3c - 0x28];
    short kind;
    unsigned char pad3e[2];
    HVec rot;
    HVec pos;
    unsigned char pad60[0x150 - 0x60];
    HVec old;
    HVec prev;
    unsigned char pad170[0x180 - 0x170];
    float radius;
    float height;
    unsigned char pad188[0x190 - 0x188];
    unsigned char fixed;
    unsigned char pad191[0x198 - 0x191];
    unsigned long long dirword;
    unsigned char pad1a0[0x1b0 - 0x1a0];
    unsigned short count;
    unsigned char pad1b2[0x1bc - 0x1b2];
    float angle;
    unsigned char pad1c0[0x1f0 - 0x1c0];
    unsigned char *rider;
} RHorse;

extern int gGameMode;
extern void normal_action(RHorse *), run_frame_horse(RHorse *), set_motion_effect_horse(RHorse *);
extern int CollisionDetectLine(void *, void *, void *, void *, int);

void renew_frame_horse(RHorse *h)
{
    HVec hit;
    float hitf[4];
    HVec line[2];
    HVec move;
    int type;
    float angle;
    float s, c, speed;

    if (h->dirword & 0xffffffff00000000ULL) {
        short *d = (short *)((char *)h + 0x19c);
        h->angle = ee_vu0_atan2((float)d[0], (float)d[1]);
    } else {
        h->angle = 6.2831855f;
    }
    if (!(gGameMode & 6) || (gGameMode & 0x10))
        normal_action(h);
    if (*h->flags & 0x80)
        h->count++;
    else
        h->count = 0;
    run_frame_horse(h);
    set_motion_effect_horse(h);
    if (gGameMode & 2) {
        switch (h->kind) {
        case 10:
            h->angle = h->rot.y;
            break;
        case 11: {
            float raw = h->rot.y + 3.1415927f;
            if (raw > 3.1415927f)
                angle = raw - 6.2831855f;
            else {
                angle = raw;
                if (angle <= -3.1415927f)
                    angle += 6.2831855f;
            }
            h->angle = angle;
            break;
        }
        case 12:
            angle = h->rot.y + -1.5707964f;
            if (angle > 3.1415927f)
                angle -= 6.2831855f;
            else if (angle <= -3.1415927f)
                angle += 6.2831855f;
            h->angle = angle;
            break;
        case 13:
            angle = h->rot.y + 1.5707964f;
            if (angle > 3.1415927f)
                angle -= 6.2831855f;
            else if (angle <= -3.1415927f)
                angle += 6.2831855f;
            h->angle = angle;
            break;
        default:
            h->angle = 6.2831855f;
            break;
        }
    }
    move.x = 0;
    move.y = 0;
    move.z = 0;
    move.w = 0;
    if (*h->flags & 0x80) {
        speed = 20.0f;
        ee_vu0_sincos(h->rot.y, &s, &c);
        move.x = s * speed;
        move.z = c * speed;
    } else if (h->angle != 6.2831855f && (*h->flags & 0x100)) {
        speed = 8.0f;
        ee_vu0_sincos(h->angle, &s, &c);
        move.x = s * speed;
        move.z = c * speed;
    }
    h->pos.x += move.x;
    h->pos.z += move.z;
    if (h->fixed == 0) {
        HVec *dir;
        ee_copy16(&h->prev, &h->old);
        ee_copy16(&h->old, &h->pos);
        if (h->rider) {
            type = 4;
            if (!h->rider[0x17])
                type = 6;
        }
        else
            type = 1;
        dir = &line[0];
        ee_vsub_xyzw(dir, &h->old, &h->prev);
        ee_vu0_normalize3(dir, dir);
        ee_vscale_xyzw(dir, dir, 180.0f);
        ee_copy16(&line[1], &h->prev);
        line[1].y = h->height;
        ee_vadd_xyzw(dir, &h->old, dir);
        line[0].y = h->radius;
        if ((short)CollisionDetectLine(&hit, hitf, &line[1], dir, type)) {
            ee_vsub_xyzw(dir, &hit, &h->old);
            h->pos.x += line[0].x;
            h->pos.z += line[0].z;
        }
    }
    if (h->rider) {
        short st = *(short *)(h->rider + 0x8c);
        if (st != 80 && st != 79) {
            float *dst = (float *)(h->rider + 0x50);
            dst[0x50 / 4] = h->pos.x;
            dst[0x54 / 4] = h->pos.y;
            dst[0x58 / 4] = h->pos.z;
            dst[0x5c / 4] = h->pos.w;
            dst[0x40 / 4] = h->rot.x;
            dst[0x44 / 4] = h->rot.y;
            dst[0x48 / 4] = h->rot.z;
            dst[0x4c / 4] = h->rot.w;
            dst[0x150 / 4] = h->old.x;
            dst[0x154 / 4] = h->old.y;
            dst[0x158 / 4] = h->old.z;
            dst[0x15c / 4] = h->old.w;
        }
    }
}
