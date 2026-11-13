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
    int p1b4;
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

extern void set_motion(int, UMotion *, float);
extern void sceVu0Normalize(UVec *, UVec *), sceVu0ScaleVector(UVec *, UVec *, float);
extern void effect_tsubazeri(UVec *, UVec *), effect_tsubazeri_light(UVec *, UVec *);

static __inline__ float normalize_angle(float a)
{
    if (a > 3.1415927f)
        return a - 6.2831855f;
    if (a <= -3.1415927f)
        return a + 6.2831855f;
    return a;
}

int check_uchiai(UInfo *a, UInfo *b)
{
    UVec dir, center;
    UMotion *ma = &a->motion;
    UMotion *mb = &b->motion;
    UAttack *atk;
    float d, dist, push, ang, back;
    int motion;
    int hit;

    if (*ma->flags & 0x08000000)
        return 0;
    if (*mb->flags & 0x08000000)
        return 0;
    if (!(ma->attack->flags & 2))
        return 0;
    if (mb->kind < 0x80)
        return 0;
    atk = mb->attack;
    if (!(atk->flags & 2))
        return 0;
    hit = 0;
    d = normalize_angle(ma->dir + mb->dir);
    dist = ee_vu0_dist3d(&ma->position, &mb->position);
    if (dist >= 340.0f)
        return hit;
    if (!(d < 0.78539819f))
        return 0;
    if (!(d > -0.78539819f))
        return 0;
    if (!((float)atk->start <= mb->frame))
        return 0;
    if (!(mb->frame <= (float)atk->end))
        return 0;
    if (a->type < 5 && b->type >= 5) {
        set_motion(110, mb, 0.0f);
        return 1;
    }
    if (b->type < 5 && a->type >= 5) {
        set_motion(110, ma, 0.0f);
        return 1;
    }
    motion = 108;
    if (dist < 200.0f) {
        push = 60.0f;
    } else {
        push = 160.0f;
        motion = 103;
    }
    set_motion(motion, ma, 0.0f);
    set_motion(motion, mb, 0.0f);
    {
        UVec *pa = &ma->position, *pb = &mb->position;
        ee_vsub_xyzw(&dir, pa, pb);
        ee_vu0_dist2d(pa, pb);
        sceVu0Normalize(&dir, &dir);
        ang = ee_vu0_atan2(dir.v[0], dir.v[2]);
        ee_vadd_xyzw(&center, pa, pb);
        sceVu0ScaleVector(&center, &center, 0.5f);
    }
    back = normalize_angle(ang + 3.1415927f);
    ma->partner = mb;
    ma->p1b4 = 0;
    mb->p1c = back;
    mb->x = center.v[0] + dir.v[0] * push;
    mb->z = center.v[2] + dir.v[2] * push;
    mb->p1c4 = 250.0f;
    mb->p1c8 = back;
    mb->dir = back;
    mb->p18 = 0;
    mb->partner = ma;
    mb->p1b4 = 0;
    ma->x = center.v[0] - dir.v[0] * push;
    ma->z = center.v[2] - dir.v[2] * push;
    ma->p1c4 = 250.0f;
    ma->p1c = ang;
    ma->p1c8 = ang;
    ma->dir = ang;
    ma->p18 = 0;
    if (ma->active && mb->active && motion == 108) {
        if (a->type == 0 || b->type == 0)
            effect_tsubazeri(&center, &dir);
        else
            effect_tsubazeri_light(&center, &dir);
    }
    return 1;
}
