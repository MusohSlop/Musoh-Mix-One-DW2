#include "frame_parity.h"
#include "017_minimap.h"
/* minimap.c: set_minimap_unit_unit - player arrow, officer and soldier markers in the unit map. */

typedef struct MarkerXYZ {
    unsigned short x, y;
    unsigned int z;
} MarkerXYZ;

typedef struct ArrowVertex {
    u64 color;
    MarkerXYZ position;
} ArrowVertex;

typedef struct ArrowBody {
    u64 primitive;
    ArrowVertex vertex[3];
    u64 pad;
} ArrowBody;

typedef struct MarkerBody {
    u64 texture, primitive, color, uv0;
    MarkerXYZ xyz0;
    u64 uv1;
    MarkerXYZ xyz1;
    u64 pad;
} MarkerBody;

typedef struct ArrowPacket {
    unsigned char header[32];
    ArrowBody body;
} ArrowPacket;

typedef struct MarkerPacket {
    unsigned char header[32];
    MarkerBody body;
} MarkerPacket;

/* unit data fields used here (unit_group entries) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the battle unit's angle and reference position where its 64-bit layout has them (0xb4, 0x1d0: the unit's
   pointers, 026_unitalgo.h) */
typedef struct MiniUnitInfo {
    unsigned char pad00[21];
    unsigned char side, pad16, rank;
    unsigned char pad18[__SIZEOF_POINTER__ == 8 ? 156 : 124];
    float angle;
    unsigned char pad98[__SIZEOF_POINTER__ == 8 ? 280 : 264];
    float x, pad1a4, z;
} MiniUnitInfo;
#else
typedef struct MiniUnitInfo {
    unsigned char pad00[21];
    unsigned char side, pad16, rank;
    unsigned char pad18[124];
    float angle;
    unsigned char pad98[264];
    float x, pad1a4, z;
} MiniUnitInfo;
#endif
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
    sceVu0FTOI4Vector(&f, &w); \
    { unsigned short x = f.h[0], y = f.h[2]; \
    arrow->vertex[n].position.x = x; \
    arrow->vertex[n].position.y = y; \
    arrow->vertex[n].position.z = 0xffff; }

void set_minimap_unit_unit(float *pos, MiniMatrix *view)
{
    short c[4];
    MiniFixed f;
    MiniVector w;
    MiniVector tri[4];
    MiniMatrix m;
    float ks[2];
    float *md;
    MarkerBody *marker;
    UnitBuff *u;
    MiniUnitInfo *info;
    float o;
    float fs;
    int i, t;
    int *mb;

    md = mini_map_data[mm_data.size];
    ks[0] = md[0] / 10000.0f;
    ks[1] = md[1] / 10000.0f;
    if (player_buff.visible) {
        for (i = 0; i < 2; i++) {
            ArrowBody *arrow;

            o = 0.0f;
            if (i == 0)
                o = 3.0f;
            arrow = &((ArrowPacket (*)[2])player_buff.packet)[MM_BUFFER][i].body;
            tri[0].v[0] = 0.0f;
            tri[0].v[1] = -(o + 3.0f);
            tri[0].v[2] = 0.0f;
            tri[0].v[3] = 1.0f;
            tri[1].v[0] = -(o + 1.5f);
            tri[1].v[1] = o * 0.5f + 3.0f;
            tri[2].v[0] = o + 1.5f;
            tri[1].v[2] = 0.0f;
            tri[1].v[3] = 1.0f;
            tri[2].v[1] = o * 0.5f + 3.0f;
            tri[2].v[2] = 0.0f;
            tri[2].v[3] = 1.0f;
            MM_UNIT_MATRIX(player_buff.unit)
            MM_ARROW_VERTEX(0)
            MM_ARROW_VERTEX(1)
            MM_ARROW_VERTEX(2)
            MM_ALPHA(arrow->vertex[0].color, (mm_data.alpha << 7) / 30);
            MM_ALPHA(arrow->vertex[1].color, (mm_data.alpha << 7) / 30);
            MM_ALPHA(arrow->vertex[2].color, (mm_data.alpha << 7) / 30);
        }
    }

    u = player_buff_child;
    mb = (int *)DW2_FRAME_PARITY_ADDR;
    for (i = 0; i < 8; i++) {
        if (u->visible) {
            int a = 96;
            MM_UNIT_MATRIX(u->unit)
            w.v[0] = w.v[1] = w.v[2] = 0.0f;
            w.v[3] = 1.0f;
            sceVu0ApplyMatrix(&w, &m, &w);
            marker = &((MarkerPacket *)u->packet)[*mb].body;
            tri[0].v[0] = w.v[0] - 3.5f;
            tri[0].v[1] = w.v[1] - 1.75f;
            tri[0].v[2] = w.v[0] + 3.5f;
            tri[0].v[3] = w.v[1] + 1.75f;
            sceVu0FTOI4Vector(&f, &tri[0]);
            marker->xyz0.x = f.v[0];
            marker->xyz0.y = f.v[1];
            marker->xyz0.z = 0xffff;
            marker->xyz1.x = f.v[2];
            marker->xyz1.y = f.v[3];
            marker->xyz1.z = 0xffff;
            if (u->distance < 20250000.0f)
                c[3] = a;
            else
                { fs = 5000.0f - ee_vu0_sqrt(u->distance); c[3] = fs * 96.0f * 500.00011920928955078125; }
            marker->color = ((u64)(c[3] * mm_data.alpha / 30) << 24) | 0x100004000ULL;
            if (c[3] < 0)
                c[3] = 0;
        }
        u++;
    }

    u = unit_buff;
    for (i = 0; i < 324; i++) {
        if (u->visible) {
            MM_UNIT_MATRIX(u->unit)
            w.v[3] = 1.0f;
            w.v[0] = w.v[1] = w.v[2] = 0.0f;
            sceVu0ApplyMatrix(&w, &m, &w);
            marker = &((MarkerPacket *)u->packet)[MM_BUFFER].body;
            tri[0].v[0] = w.v[0] - 3.5f;
            tri[0].v[1] = w.v[1] - 1.75f;
            tri[0].v[2] = w.v[0] + 3.5f;
            tri[0].v[3] = w.v[1] + 1.75f;
            sceVu0FTOI4Vector(&f, &tri[0]);
            info = UINFO(u->unit);
            marker->xyz0.x = f.v[0];
            marker->xyz0.y = f.v[1];
            marker->xyz0.z = 0xffff;
            marker->xyz1.x = f.v[2];
            marker->xyz1.y = f.v[3];
            marker->xyz1.z = 0xffff;
            if (info->rank < 5) {
                if (info->side == 0) {
                    c[0] = 64;
                    c[1] = 64;
                    c[2] = 128;
                    t = u->timer;
                    c[3] = 128;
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
                    int tt;
                    c[0] = 128;
                    c[1] = 64;
                    c[2] = 64;
                    c[3] = 128;
                    tt = u->timer;
                    if (tt < 60) {
                        c[0] += (128 - c[0]) * tt / 60;
                        c[1] += (112 - c[1]) * tt / 60;
                        c[2] += (112 - c[2]) * tt / 60;
                    } else {
                        c[0] = 128 - (128 - c[0]) * (tt - 60) / 60;
                        c[1] = 112 - (112 - c[1]) * (tt - 60) / 60;
                        c[2] = 112 - (112 - c[2]) * (tt - 60) / 60;
                    }
                }
            } else if (info->side == 0) {
                c[0] = 0;
                c[1] = 0;
                c[2] = 128;
                c[3] = 96;
            } else {
                c[0] = 128;
                c[1] = 0;
                c[2] = 0;
                c[3] = 96;
            }
            if (u->distance >= 20250000.0f)
                { fs = 5000.0f - ee_vu0_sqrt(u->distance); c[3] = c[3] * fs / 500.0001220703125f; }
            marker->color = (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) |
                           ((u64)(c[3] * mm_data.alpha / 30) << 24) | ((u64)1 << 32);
        }
        u++;
    }
}
