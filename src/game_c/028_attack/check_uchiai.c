#include "ee_macros.h"

typedef struct __attribute__((aligned(16))) UVec { float v[4]; } UVec;
typedef struct UAttack {
    unsigned char pad0[4];
    unsigned short flags;
    unsigned char pad6[4];
    unsigned char start, end;
} UAttack;
typedef struct UMotion {
    float frame;
    unsigned char pad4[0x18 - 4];
    int p18;
    float p1c;
    unsigned char pad20[4];
    int *flags;
    unsigned char pad28[4];
    UAttack *attack;
    unsigned char pad30[0x3c - 0x30];
    short kind;
    unsigned char pad3e[0x44 - 0x3e];
    float dir;
    unsigned char pad48[0x50 - 0x48];
    float x, y, z, w;
    unsigned char pad60[0x150 - 0x60];
    UVec position;
    unsigned char pad160[0x190 - 0x160];
    unsigned char active;
    unsigned char pad191[0x1b4 - 0x191];
    short p1b4;
    unsigned char pad1b6[2];
    unsigned char pad1b8[0x1c4 - 0x1b8];
    float p1c4, p1c8;
    struct UMotion *partner;
} UMotion;
typedef struct UInfo {
    unsigned char pad0[0x17];
    unsigned char type;
    unsigned char pad18[0x50 - 0x18];
    UMotion motion;
} UInfo;

extern void set_motion(float, int, UMotion *);
extern void sceVu0Normalize(UVec *, UVec *), sceVu0ScaleVector(UVec *, UVec *, float);
extern void effect_tsubazeri(UVec *, UVec *), effect_tsubazeri_light(UVec *, UVec *);

static __inline__ float normalize_angle(float a)
{
    float result;
    if (a > 3.1415927f)
        result = a - 6.2831855f;
    else {
        result = a;
        if (result <= -3.1415927f)
            result += 6.2831855f;
    }
    return result;
}

int check_uchiai(UInfo *a, UInfo *b)
{
    UVec dir, center;
    UMotion *ma = &a->motion;
    UMotion *mb = &b->motion;
    UAttack *atk;
    UVec *pa, *pb;
    float d, dist, back;
    int motion;
    int hit = 0;

    if (*ma->flags & 0x08000000)
        goto bad_flags;
    if (*mb->flags & 0x08000000)
        goto done;
    if (!(ma->attack->flags & 2))
        goto done;
    if (mb->kind < 0x80)
        goto done;
    atk = mb->attack;
    if (!(atk->flags & 2)) {
bad_flags:
        return 0;
    }
    {
        float angle = ma->dir + mb->dir;
        if (angle > 3.1415927f)
            d = angle - 6.2831855f;
        else {
            d = angle;
            if (d <= -3.1415927f)
                d += 6.2831855f;
        }
    }
    pa = &ma->position;
    pb = &mb->position;
    dist = ee_vu0_dist3d(pa, pb);
    if (!(dist < 340.0f))
        goto done;
    if (!(d < 0.78539819f))
        goto done;
    if (!(d > -0.78539819f))
        goto done;
    if (!((float)atk->start <= mb->frame))
        goto done;
    if (!(mb->frame <= (float)atk->end))
        goto done;
    if (a->type < 5 && b->type >= 5) {
        set_motion(0.0f, 110, mb);
        hit = 1;
        goto done;
    }
    if (b->type < 5 && a->type >= 5) {
        set_motion(0.0f, 110, ma);
        hit = 1;
        goto done;
    }
    if (dist < 200.0f) {
        motion = 108;
        dist = 60.0f;
    } else {
        dist = 160.0f;
        motion = 103;
    }
    set_motion(0.0f, motion, ma);
    set_motion(0.0f, motion, mb);
    {
        ee_vsub_xyzw(&dir, pb, pa);
        ee_vu0_dist2d(pb, pa);
        sceVu0Normalize(&dir, &dir);
        d = ee_vu0_atan2(dir.v[0], dir.v[2]);
        ee_vadd_xyzw(&center, pb, pa);
        sceVu0ScaleVector(&center, &center, 0.5f);
    }
    back = normalize_angle(d + 3.1415927f);
    ma->partner = mb;
    ma->p1b4 = 0;
    mb->p1c = back;
    mb->x = center.v[0] + dir.v[0] * dist;
    mb->z = center.v[2] + dir.v[2] * dist;
    mb->p1c4 = 250.0f;
    mb->p1c8 = back;
    mb->dir = back;
    mb->p18 = 0;
    mb->partner = ma;
    mb->p1b4 = 0;
    ma->x = center.v[0] - dir.v[0] * dist;
    ma->z = center.v[2] - dir.v[2] * dist;
    ma->p1c4 = 250.0f;
    ma->p1c = d;
    ma->p1c8 = d;
    ma->dir = d;
    ma->p18 = 0;
    if (ma->active && mb->active && motion == 108) {
        if (a->type == 0 || b->type == 0)
            effect_tsubazeri(&center, &dir);
        else
            effect_tsubazeri_light(&center, &dir);
    }
    hit = 1;
done:
    return hit;
}
