#include "ee_macros.h"
#include "034_horse.h"

typedef struct __attribute__((aligned(16))) HVec { float x, y, z, w; } HVec;
typedef union HorseInput {
    unsigned long long bits;
    struct {
        unsigned int other;
        short y, x;
    } axes;
} HorseInput;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct RHorse { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[32]; void *dw2_p20;
    HorseMotion *motion;
    unsigned char pad28[0]; void *dw2_p28[5];
    short kind;
    unsigned char pad3e[2];
    HVec rot;
    HVec pos;
    unsigned char pad60[96]; void *dw2_pc0[3]; unsigned char dw2_pad60_cc[4]; char dw2_ad0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad60_d0[128];
    HVec old;
    HVec prev;
    unsigned char pad170[0x180 - 0x170];
    float end_height;
    float start_height;
    unsigned char pad188[0x190 - 0x188];
    unsigned char fixed;
    unsigned char pad191[0x198 - 0x191];
    HorseInput input;
    unsigned char pad1a0[12]; void *dw2_p1ac;
    unsigned short count;
    unsigned char pad1b2[0x1bc - 0x1b2];
    float angle;
    unsigned char pad1c0[12]; void *dw2_p1cc; unsigned char dw2_pad1d0[0x20];
    HorseUnit *rider;
    unsigned char tail[0xc];
} RHorse;
#else
typedef struct RHorse {
    unsigned char pad0[0x24];
    HorseMotion *motion;
    unsigned char pad28[0x3c - 0x28];
    short kind;
    unsigned char pad3e[2];
    HVec rot;
    HVec pos;
    unsigned char pad60[0x150 - 0x60];
    HVec old;
    HVec prev;
    unsigned char pad170[0x180 - 0x170];
    float end_height;
    float start_height;
    unsigned char pad188[0x190 - 0x188];
    unsigned char fixed;
    unsigned char pad191[0x198 - 0x191];
    HorseInput input;
    unsigned char pad1a0[0x1b0 - 0x1a0];
    unsigned short count;
    unsigned char pad1b2[0x1bc - 0x1b2];
    float angle;
    unsigned char pad1c0[0x1f0 - 0x1c0];
    HorseUnit *rider;
    unsigned char tail[0xc];
} RHorse;
#endif

/* Unit type at 0x17 and the embedded frame motion at 0x50 + 0x3c. */
typedef struct HorseRiderState {
    unsigned char pad0[0x17];
    unsigned char type;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char pad18[(__SIZEOF_POINTER__ == 8 ? 0x50 + 0x58 : 0x8c) - 0x18];   /* (64-bit: 021_frame.h Frame's motion at 0x58) */
#else
    unsigned char pad18[0x8c - 0x18];
#endif
    short motion;
} HorseRiderState;

extern int normal_action(RHorse *);
extern void run_frame_horse(HorseInfo *), set_motion_effect_horse(HorseInfo *);
extern int CollisionDetectLine(float *, float *, const float *, const float *, short);

void renew_frame_horse(RHorse *h)
{
    HorseVector hit;
    float hitf[4];
    HorseVector line[2];
    HVec move;
    int type;
    float angle;
    float s, c, speed;
    HorseInfo *horse = (HorseInfo *)h;

    if (h->input.bits & 0xffffffff00000000ULL) {
        h->angle = ee_vu0_atan2((float)h->input.axes.y, (float)h->input.axes.x);
    } else {
        h->angle = 6.2831855f;
    }
    if (!(gGameMode & 6) || (gGameMode & 0x10))
        normal_action(h);
    if (h->motion->flags & 0x80)
        h->count++;
    else
        h->count = 0;
    run_frame_horse((HorseInfo *)h);
    set_motion_effect_horse((HorseInfo *)h);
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
    if (h->motion->flags & 0x80) {
        speed = HORSE_RUN_SPEED;
        ee_vu0_sincos(h->rot.y, &s, &c);
        move.x = s * speed;
        move.z = c * speed;
    } else if (h->angle != 6.2831855f && (h->motion->flags & 0x100)) {
        speed = HORSE_WALK_SPEED;
        ee_vu0_sincos(h->angle, &s, &c);
        move.x = s * speed;
        move.z = c * speed;
    }
    h->pos.x += move.x;
    h->pos.z += move.z;
    if (h->fixed == 0) {
        float *dir;
        ee_copy16(&h->prev, &h->old);
        ee_copy16(&h->old, &h->pos);
        if (horse->rider) {
            type = 4;
            if (!((const HorseRiderState *)horse->rider)->type)
                type = 6;
        }
        else
            type = 1;
        dir = line[0];
        ee_vsub_xyzw(dir, &h->old, &h->prev);
        ee_vu0_normalize3(dir, dir);
        ee_vscale_xyzw(dir, dir, 180.0f);
        ee_copy16(line[1], &h->prev);
        line[1][1] = h->start_height;
        ee_vadd_xyzw(dir, &h->old, dir);
        line[0][1] = h->end_height;
        if ((short)CollisionDetectLine(hit, hitf, line[1], dir, type)) {
            ee_vsub_xyzw(dir, hit, &h->old);
            h->pos.x += line[0][0];
            h->pos.z += line[0][2];
        }
    }
    {
        HorseUnit *rider = horse->rider;
        int motion;

        if (!rider)
            return;
        motion = ((const HorseRiderState *)rider)->motion;
        if (motion == 80)
            return;
        if (motion == 79)
            return;
        {
            HorseFrame *dst = &rider->frame;
            dst->position[0] = h->pos.x;
            dst->position[1] = h->pos.y;
            dst->position[2] = h->pos.z;
            dst->position[3] = h->pos.w;
            dst->rotation[0] = h->rot.x;
            dst->rotation[1] = h->rot.y;
            dst->rotation[2] = h->rot.z;
            dst->rotation[3] = h->rot.w;
            dst->previous[0] = h->old.x;
            dst->previous[1] = h->old.y;
            dst->previous[2] = h->old.z;
            dst->previous[3] = h->old.w;
        }
    }
}
