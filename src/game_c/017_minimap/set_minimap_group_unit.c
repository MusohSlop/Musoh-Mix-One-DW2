#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "017_minimap.h"
/* minimap.c: set_minimap_group_unit - the player's group arrow and the group markers of both sides. */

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

/* group_info entry: map position, side, state and the leader's data */
typedef struct MiniGroupInfo {
    float x, z;
    unsigned char pad08[16];
    float angle;
    unsigned char pad1c[20];
    unsigned char side, state;
    unsigned char pad32[26];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(unsigned char) leader;
#else
    unsigned char *leader;
#endif
} MiniGroupInfo;

#define MM_TRI_VERTEX(n, src) \
    { float *md; MiniGroupInfo *info; \
    sceVu0ApplyMatrix(&t, &m, src); \
    { float (*mt)[4] = mini_map_data; md = mt[mm_data.size]; } \
    info = pgroup_buff.info; \
    t.v[0] += pos[0] + info->x * md[0] / 80000.0f; \
    t.v[1] *= 0.5f; \
    t.v[1] += pos[1] + (md[1] - info->z * md[1] / 80000.0f); \
    sceVu0FTOI4Vector(&f, &t); \
    { unsigned short x = f.h[0], y = f.h[2]; \
      arrow->vertex[n].position.x = x; \
      arrow->vertex[n].position.y = y; \
      arrow->vertex[n].position.z = 0xffff; } }

void set_minimap_group_unit(float *pos, float *scale)
{
    short c[4];
    MiniFixed f;
    MiniVector t;
    MiniMatrix m;
    MiniVector tri[4];
    MiniGroupInfo *info;
    MiniGroupInfo *ia, *ic;
    GroupBuff *g;
    MarkerBody *marker;
    float *md;
    float o, mx, mz;
    int side, i;

    if (pgroup_buff.visible) {
        for (side = 0; side < 2; side++) {
            ArrowBody *arrow;

            o = 0.0f;
            if (side == 0)
                o = 3.0f;
            arrow = &((ArrowPacket (*)[2])pgroup_buff.packet)[MM_BUFFER][side].body;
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
            MM_ALPHA(arrow->vertex[0].color, (mm_data.alpha << 7) / 30);
            MM_ALPHA(arrow->vertex[1].color, (mm_data.alpha << 7) / 30);
            MM_ALPHA(arrow->vertex[2].color, (mm_data.alpha << 7) / 30);
        }
    }

    g = group_buff[0];
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 255; i++) {
            if (g->visible) {
                ia = g->info;
                md = mini_map_data[mm_data.size];
                marker = &((MarkerPacket *)g->packet)[MM_BUFFER].body;
                mx = md[0];
                mz = md[1];
                t.v[0] = pos[0] + -3.5f + ia->x * mx / 80000.0f;
                t.v[1] = pos[1] + -1.75f + (mz - ia->z * mz / 80000.0f);
                t.v[2] = pos[0] + 3.5f + ia->x * mx / 80000.0f;
                t.v[3] = pos[1] + 1.75f + (mz - ia->z * mz / 80000.0f);
                sceVu0FTOI4Vector(&f, &t);
                {
                    unsigned short x0 = f.v[0], y0 = f.v[1], x1 = f.v[2], y1 = f.v[3];
                    marker->xyz0.z = 0xffff;
                    marker->xyz0.x = x0;
                    marker->xyz0.y = y0;
                    marker->xyz1.x = x1;
                    marker->xyz1.y = y1;
                    marker->xyz1.z = 0xffff;
                }
                info = g->info;
                /* SHOW OFFICERS ON MINIMAP (0x22451c): the bright mark for every leader of the kinds under 5 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if (MOD_PICK(MINIMAP_OFFICERS, DW2_REL(info->leader)[16] == 1, DW2_REL(info->leader)[16] < 5)) {
#else
                if (MOD_PICK(MINIMAP_OFFICERS, info->leader[16] == 1, info->leader[16] < 5)) {
#endif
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
                ic = g->info;
                if (ic->state == 2) {
                    if (g->timer < 60) {
                        c[0] += (255 - c[0]) * g->timer / 60;
                        c[1] += (255 - c[1]) * g->timer / 60;
                        c[2] += (64 - c[2]) * g->timer / 60;
                    } else {
                        c[0] = 255 - (255 - c[0]) * (g->timer - 60) / 60;
                        c[1] = 255 - (255 - c[1]) * (g->timer - 60) / 60;
                        c[2] = 64 - (64 - c[2]) * (g->timer - 60) / 60;
                    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                } else if (DW2_REL(ic->leader)[16] == 1) {
#else
                } else if (ic->leader[16] == 1) {
#endif
                    if (ic->side == 0) {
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
                marker->color = (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) | ((u64)c[3] << 24) | ((u64)1 << 32);
            }
            g++;
        }
    }
}
