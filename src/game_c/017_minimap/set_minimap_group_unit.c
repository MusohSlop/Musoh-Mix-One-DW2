#include "017_minimap.h"
/* minimap.c: set_minimap_group_unit - the player's group arrow and the group markers of both sides. */

#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
typedef struct MiniIVector { int v[4]; } MiniIVector __attribute__((aligned(16)));
/* group_info entry: map position, side, state and the leader's data */
typedef struct MiniGroupInfo {
    float x, z;
    unsigned char pad08[16];
    float angle;
    unsigned char pad1c[20];
    unsigned char side, state;
    unsigned char pad32[26];
    unsigned char *leader;
} MiniGroupInfo;

#define MM_TRI_VERTEX(n, src) \
    { float *md; MiniGroupInfo *info; \
    sceVu0ApplyMatrix(&t, &m, src); \
    md = mini_map_data[mm_data.size]; \
    info = pgroup_buff.info; \
    t.v[0] += pos[0] + info->x * md[0] / 80000.0f; \
    t.v[1] *= 0.5f; \
    t.v[1] += pos[1] + (md[1] - info->z * md[1] / 80000.0f); \
    sceVu0FTOI4Vector((MiniFixed *)&f, &t); \
    { unsigned short x = f.v[0], y = f.v[1]; \
      P16(q, (n) * 16 + 16) = x; \
      P16(q, (n) * 16 + 18) = y; \
      P32(q, (n) * 16 + 20) = 0xffff; } }

void set_minimap_group_unit(float *pos, float *scale)
{
    short c[4];
    MiniIVector f;
    MiniVector t;
    MiniMatrix m;
    MiniVector tri[3];
    MiniGroupInfo *info;
    GroupBuff *g;
    unsigned char *q;
    float *md;
    float o, mx, mz;
    int side, i;

    if (pgroup_buff.visible) {
        for (side = 0; side < 2; side++) {
            o = 0.0f;
            if (side == 0)
                o = 3.0f;
            q = pgroup_buff.packet + side * 0x60 + MM_BUFFER * 0xc0 + 32;
            tri[0].v[0] = 0.0f;
            tri[0].v[1] = -(o + 6.0f);
            tri[0].v[2] = 0.0f;
            tri[0].v[3] = 1.0f;
            tri[1].v[0] = -(o + 3.0f);
            tri[1].v[1] = o * 0.5f + 6.0f;
            tri[1].v[2] = 0.0f;
            tri[1].v[3] = 1.0f;
            tri[2].v[0] = o + 3.0f;
            tri[2].v[1] = o * 0.5f + 6.0f;
            tri[2].v[2] = 0.0f;
            tri[2].v[3] = 1.0f;
            ee_unit_matrix(&m);
            ee_vu0_rot_matrix_z(&m, &m, ((MiniGroupInfo *)pgroup_buff.info)->angle);
            MM_TRI_VERTEX(0, &tri[0])
            MM_TRI_VERTEX(1, &tri[1])
            MM_TRI_VERTEX(2, &tri[2])
            MM_ALPHA(P64(q, 8), (mm_data.alpha << 7) / 30);
            MM_ALPHA(P64(q, 24), (mm_data.alpha << 7) / 30);
            MM_ALPHA(P64(q, 40), (mm_data.alpha << 7) / 30);
        }
    }

    g = group_buff[0];
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 255; i++) {
            if (g->visible) {
                info = g->info;
                md = mini_map_data[mm_data.size];
                q = g->packet + MM_BUFFER * 0x60 + 32;
                mx = md[0];
                mz = md[1];
                t.v[0] = pos[0] + -3.5f + info->x * mx / 80000.0f;
                t.v[1] = pos[1] + -1.75f + (mz - info->z * mz / 80000.0f);
                t.v[2] = pos[0] + 3.5f + info->x * mx / 80000.0f;
                t.v[3] = pos[1] + 1.75f + (mz - info->z * mz / 80000.0f);
                sceVu0FTOI4Vector((MiniFixed *)&f, &t);
                {
                    unsigned short x0 = f.v[0], y0 = f.v[1], x1 = f.v[2], y1 = f.v[3];
                    P16(q, 0x20) = x0;
                    P16(q, 0x22) = y0;
                    P16(q, 0x30) = x1;
                    P16(q, 0x32) = y1;
                }
                info = g->info;
                P32(q, 0x24) = 0xffff;
                P32(q, 0x34) = 0xffff;
                if (info->leader[16] == 1) {
                    if (info->side == 0) {
                        c[0] = 64; c[1] = 64; c[2] = 128;
                        c[3] = (mm_data.alpha << 7) / 30;
                    } else {
                        c[0] = 128; c[1] = 64; c[2] = 64;
                        c[3] = (mm_data.alpha << 7) / 30;
                    }
                } else {
                    if (info->side == 0) {
                        c[0] = 0; c[1] = 0; c[2] = 128;
                        c[3] = (mm_data.alpha << 6) / 30;
                    } else {
                        c[0] = 128; c[1] = 0; c[2] = 0;
                        c[3] = (mm_data.alpha << 6) / 30;
                    }
                }
                info = g->info;
                if (info->state == 2) {
                    if (g->timer < 60) {
                        c[0] += (255 - c[0]) * g->timer / 60;
                        c[1] += (255 - c[1]) * g->timer / 60;
                        c[2] += (64 - c[2]) * g->timer / 60;
                    } else {
                        c[0] = 255 - (255 - c[0]) * (g->timer - 60) / 60;
                        c[1] = 255 - (255 - c[1]) * (g->timer - 60) / 60;
                        c[2] = 64 - (64 - c[2]) * (g->timer - 60) / 60;
                    }
                } else if (info->leader[16] == 1) {
                    if (info->side == 0) {
                        if (g->timer < 60) {
                            c[0] = 64; c[1] = 64; c[2] = 128;
                        } else {
                            c[0] = 112; c[1] = 112; c[2] = 128;
                        }
                    } else {
                        if (g->timer < 60) {
                            c[0] = 128; c[1] = 64; c[2] = 64;
                        } else {
                            c[0] = 128; c[1] = 112; c[2] = 112;
                        }
                    }
                }
                P64(q, 0x10) = (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) | ((u64)c[3] << 24) | ((u64)1 << 32);
            }
            g++;
        }
    }
}
