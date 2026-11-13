#include "017_minimap.h"
/* minimap.c: set_minimap_unit_unit - player arrow, officer and soldier markers in the unit map. */

#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
typedef struct MiniIVector { int v[4]; } MiniIVector __attribute__((aligned(16)));
/* unit data fields used here (unit_group entries) */
typedef struct MiniUnitInfo {
    unsigned char pad00[21];
    unsigned char side, pad16, rank;
    unsigned char pad18[124];
    float angle;
    unsigned char pad98[264];
    float x, pad1a4, z;
} MiniUnitInfo;
extern void sceVu0MulMatrix(MiniMatrix *, MiniMatrix *, MiniMatrix *);

#define UINFO(p) ((MiniUnitInfo *)(p))
#define MM_UNIT_MATRIX(info) \
    ee_unit_matrix(&m); \
    ee_vu0_rot_matrix_z(&m, &m, UINFO(info)->angle); \
    w.v[0] = 1.0f; \
    w.v[1] = 0.5f; \
    w.v[2] = 1.0f; \
    w.v[3] = 1.0f; \
    ScaleMatrix(&m, &w); \
    w.v[0] = (UINFO(info)->x - UINFO(player_buff.unit)->x) * ks[0]; \
    w.v[1] = -(UINFO(info)->z - UINFO(player_buff.unit)->z) * ks[1]; \
    w.v[2] = 0; \
    w.v[3] = 0; \
    sceVu0TransMatrix(&m, &m, &w); \
    sceVu0MulMatrix(&m, view, &m);

#define MM_ARROW_VERTEX(n) \
    sceVu0ApplyMatrix(&w, &m, &tri[n]); \
    sceVu0FTOI4Vector((MiniFixed *)&f, &w); \
    P16(q, (n) * 16 + 16) = f.v[0]; \
    P16(q, (n) * 16 + 18) = f.v[1]; \
    P32(q, (n) * 16 + 20) = 0xffff;

void set_minimap_unit_unit(float *pos, MiniMatrix *view)
{
    short c[4];
    MiniIVector f;
    MiniVector w;
    MiniMatrix m;
    float ks[2];
    float *md;
    unsigned char *q;
    UnitBuff *u;
    MiniUnitInfo *info;
    float o;
    int k, i, t;

    md = mini_map_data[mm_data.size];
    ks[0] = md[0] / 10000.0f;
    ks[1] = md[1] / 10000.0f;
    if (player_buff.visible) {
        for (k = 0; k < 2; k++) {
            MiniVector tri[3];

            o = 0.0f;
            if (k == 0)
                o = 3.0f;
            q = player_buff.packet + k * 0x60 + MM_BUFFER * 0xc0 + 32;
            tri[0].v[0] = 0.0f;
            tri[0].v[1] = -(o + 3.0f);
            tri[0].v[2] = 0.0f;
            tri[0].v[3] = 1.0f;
            tri[1].v[0] = -(o + 1.5f);
            tri[1].v[1] = o * 0.5f + 3.0f;
            tri[1].v[2] = 0.0f;
            tri[1].v[3] = 1.0f;
            tri[2].v[0] = o + 1.5f;
            tri[2].v[1] = o * 0.5f + 3.0f;
            tri[2].v[2] = 0.0f;
            tri[2].v[3] = 1.0f;
            MM_UNIT_MATRIX(player_buff.unit)
            MM_ARROW_VERTEX(0)
            MM_ARROW_VERTEX(1)
            MM_ARROW_VERTEX(2)
            MM_ALPHA(P64(q, 8), (mm_data.alpha << 7) / 30);
            MM_ALPHA(P64(q, 24), (mm_data.alpha << 7) / 30);
            MM_ALPHA(P64(q, 40), (mm_data.alpha << 7) / 30);
        }
    }

    u = player_buff_child;
    for (i = 0; i < 8; i++) {
        if (u->visible) {
            MiniVector r;

            MM_UNIT_MATRIX(u->unit)
            w.v[0] = w.v[1] = w.v[2] = 0.0f;
            w.v[3] = 1.0f;
            sceVu0ApplyMatrix(&w, &m, &w);
            q = u->packet + MM_BUFFER * 0x60 + 32;
            r.v[0] = w.v[0] - 3.5f;
            r.v[1] = w.v[1] - 1.75f;
            r.v[2] = w.v[0] + 3.5f;
            r.v[3] = w.v[1] + 1.75f;
            sceVu0FTOI4Vector((MiniFixed *)&f, &r);
            P16(q, 0x20) = f.v[0];
            P16(q, 0x22) = f.v[1];
            P32(q, 0x24) = 0xffff;
            P16(q, 0x30) = f.v[2];
            P16(q, 0x32) = f.v[3];
            P32(q, 0x34) = 0xffff;
            if (u->distance < 20250000.0f)
                c[3] = 96;
            else
                c[3] = (5000.0f - ee_vu0_sqrt(u->distance)) * 96.0f * 500.00011920928955078125;
            P64(q, 0x10) = ((u64)(c[3] * mm_data.alpha / 30) << 24) | 0x100004000ULL;
            if (c[3] < 0)
                c[3] = 0;
        }
        u++;
    }

    u = unit_buff;
    for (i = 0; i < 324; i++) {
        if (u->visible) {
            MiniVector r;

            MM_UNIT_MATRIX(u->unit)
            w.v[0] = w.v[1] = w.v[2] = 0.0f;
            w.v[3] = 1.0f;
            sceVu0ApplyMatrix(&w, &m, &w);
            q = u->packet + MM_BUFFER * 0x60 + 32;
            r.v[0] = w.v[0] - 3.5f;
            r.v[1] = w.v[1] - 1.75f;
            r.v[2] = w.v[0] + 3.5f;
            r.v[3] = w.v[1] + 1.75f;
            sceVu0FTOI4Vector((MiniFixed *)&f, &r);
            info = UINFO(u->unit);
            P16(q, 0x20) = f.v[0];
            P16(q, 0x22) = f.v[1];
            P32(q, 0x24) = 0xffff;
            P16(q, 0x30) = f.v[2];
            P16(q, 0x32) = f.v[3];
            P32(q, 0x34) = 0xffff;
            if (info->rank < 5) {
                if (info->side == 0) {
                    c[0] = 64; c[1] = 64; c[2] = 128; c[3] = 128;
                    t = u->timer;
                    if (t < 60) {
                        c[0] += (112 - c[0]) * t / 60;
                        c[1] += (112 - c[1]) * t / 60;
                        c[2] += (128 - c[2]) * t / 60;
                    } else {
                        c[0] = 112 - (112 - c[0]) * (t - 60) / 60;
                        c[1] = 112 - (112 - c[1]) * (t - 60) / 60;
                        c[2] = 128 - (128 - c[2]) * (t - 60) / 60;
                    }
                } else {
                    c[0] = 128; c[1] = 64; c[2] = 64; c[3] = 128;
                    t = u->timer;
                    if (t < 60) {
                        c[0] = 128;
                        c[1] += (112 - c[1]) * t / 60;
                        c[2] += (112 - c[2]) * t / 60;
                    } else {
                        c[0] = 128;
                        c[1] = 112 - (112 - c[1]) * (t - 60) / 60;
                        c[2] = 112 - (112 - c[2]) * (t - 60) / 60;
                    }
                }
            } else {
                c[3] = 96;
                if (info->side == 0) {
                    c[0] = 0; c[1] = 0; c[2] = 128;
                } else {
                    c[0] = 128; c[1] = 0; c[2] = 0;
                }
            }
            if (u->distance >= 20250000.0f)
                c[3] = c[3] * (5000.0f - ee_vu0_sqrt(u->distance)) / 500.0001f;
            P64(q, 0x10) = (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) |
                           ((u64)(c[3] * mm_data.alpha / 30) << 24) | ((u64)1 << 32);
        }
        u++;
    }
}
