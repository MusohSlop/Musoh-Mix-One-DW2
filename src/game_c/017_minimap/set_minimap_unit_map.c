#include "017_minimap.h"
/* minimap.c: set_minimap_unit_map - circular unit map: filled disc and ring (map texture
   coordinates) as 32-segment triangle fan and quad strip. */

typedef struct MiniMapVertex {
    u64 rgbaq;
    unsigned short u, v;
    unsigned int uv_padding;
    unsigned short x, y;
    unsigned int z;
} MiniMapVertex;

typedef struct MiniMapPrimitive {
    u64 tex0, prim;
} MiniMapPrimitive;

typedef struct MiniMapFan {
    MiniMapPrimitive primitive;
    MiniMapVertex vertex[3];
    u64 padding;                 /* Round the GIF register list to a quadword. */
} MiniMapFan;

typedef struct MiniMapStrip {
    MiniMapPrimitive primitive;
    MiniMapVertex vertex[4];
} MiniMapStrip;

typedef struct MiniMapPacketHeader {
    unsigned int vif[4];
    u64 gif[2];
} MiniMapPacketHeader;

typedef struct MiniMapFanPacket {
    MiniMapPacketHeader header;
    MiniMapFan fan[32];
} MiniMapFanPacket;

typedef struct MiniMapStripPacket {
    MiniMapPacketHeader header;
    MiniMapStrip strip[32];
} MiniMapStripPacket;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the battle unit's pointers and 64-bit alignments, as every view of it has them (m64_views.py) */
typedef struct MiniPlayer { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    MiniUnit unit;
    unsigned char pad1d[0x70 - sizeof(MiniUnit)];
    void *dw2_p70, *dw2_p74, *dw2_p78, *dw2_p7c, *dw2_p80, *dw2_p84, *dw2_p88;
    unsigned char dw2_pad_8c[4];
    char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_pad_90[0x10];
    float world[4];               /* 0xa0 */
    unsigned char padb0[96]; void *dw2_p110[3]; unsigned char dw2_padb0_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_padb0_120[128];
    char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float position[4];            /* 0x1a0 */
    unsigned char pad1b0[0x4c];
    void *dw2_p1fc;
    unsigned char dw2_pad_200[0x1c];
    void *dw2_p21c;
    unsigned char dw2_pad_220[0x30];
} MiniPlayer;
#else
typedef struct MiniPlayer {
    MiniUnit unit;
    unsigned char pad1d[0xa0 - sizeof(MiniUnit)];
    float world[4];               /* 0xa0 */
    unsigned char padb0[0xf0];
    float position[4];            /* 0x1a0 */
    unsigned char pad1b0[0xa0];
} MiniPlayer;
#endif

#define MM_VERTEX(n) (((MiniMapVertex *)(q + sizeof(MiniMapPrimitive)))[n])
#define MM_XYZ(n, src) \
    sceVu0FTOI4Vector(&f, src); \
    MM_VERTEX(n).x = f.v[0]; \
    MM_VERTEX(n).y = f.v[1]; \
    MM_VERTEX(n).z = 0xffff;
#define MM_UV(n, src, xfield) \
    sceVu0ApplyMatrix(&w, &m, src); \
    w.v[0] = ((MiniPlayer *)player_buff.unit)->xfield * 1.975f / 1000.0f + 769.0f + w.v[0]; \
    w.v[1] = ((MiniPlayer *)player_buff.unit)->position[2] * 1.975f / 1000.0f + 1.0f + w.v[1]; \
    sceVu0FTOI4Vector(&f, &w); \
    MM_VERTEX(n).u = f.v[0]; \
    MM_VERTEX(n).v = f.v[1];
#define MM_RGBAQ(c, q) \
    ((u64)(c)[0] | ((u64)(c)[1] << 8) | ((u64)(c)[2] << 16) | ((u64)(c)[3] << 24) | ((u64)*(unsigned int *)&(q) << 32))

void set_minimap_unit_map(float *pos, float angle)
{
    unsigned short c[4];
    MiniFixed f;
    MiniVector w;
    MiniVector v[4];
    MiniMatrix m;
    unsigned char *base, *base4, *q;
    float s, co;
    float one;
    int i;

    base = map_u_buff[MM_BUFFER];
    one = 1.0f;
    ee_unit_matrix(&m);
    ee_vu0_rot_matrix_z(&m, &m, angle);

    /* disc: triangle fan around the player */
    {
        float center_x = pos[0], center_y = pos[1], z;
        v[0].v[0] = center_x;
        v[0].v[1] = center_y;
        v[0].v[3] = 1.0f;
        v[0].v[2] = 0;
        z = v[0].v[2];
        ee_vu0_sincos(z, &s, &co);
        v[2].v[0] = center_x + s * mini_map_data[mm_data.size][0] * 0.5f * 0.9f;
        v[2].v[2] = z;
        v[2].v[3] = 1.0f;
        v[2].v[1] = center_y + co * mini_map_data[mm_data.size][0] * 0.5f * 0.9f * 0.5f;
    }
    q = (unsigned char *)((MiniMapFanPacket *)base)->fan;
    for (i = 0; i < 32; i++) {
        ee_copy16(&v[1], &v[2]);
        ee_vu0_sincos((i + 1) * 6.2831855f / 32.0f, &s, &co);
        v[2].v[2] = 0;
        v[2].v[0] = pos[0] + s * mini_map_data[mm_data.size][0] * 0.5f * 0.9f;
        v[2].v[3] = 1.0f;
        v[2].v[1] = pos[1] + co * mini_map_data[mm_data.size][0] * 0.5f * 0.9f * 0.5f;
        MM_XYZ(0, &v[0])
        MM_XYZ(1, &v[1])
        MM_XYZ(2, &v[2])
        q += sizeof(MiniMapFan);
    }

    {
        float zero;
        v[0].v[0] = 0;
        v[0].v[1] = 0;
        v[0].v[2] = 0;
        v[0].v[3] = 1.0f;
        zero = v[0].v[0];
        ee_vu0_sincos(zero, &s, &co);
        v[2].v[3] = 1.0f;
        v[2].v[0] = s * 10.0f * 0.9f;
        v[2].v[1] = -co * 10.0f * 0.9f;
        v[2].v[2] = zero;
    }
    q = (unsigned char *)((MiniMapFanPacket *)base)->fan;
    for (i = 0; i < 32; i++) {
        ee_copy16(&v[1], &v[2]);
        ee_vu0_sincos((i + 1) * 6.2831855f / 32.0f, &s, &co);
        v[2].v[2] = 0;
        v[2].v[3] = 1.0f;
        v[2].v[1] = -co * 10.0f * 0.9f;
        v[2].v[0] = s * 10.0f * 0.9f;
        /* The first fan UV uses the unit position; later UVs use the 0x1a0 coordinates. */
        MM_UV(0, &v[0], world[0])
        MM_UV(1, &v[1], position[0])
        MM_UV(2, &v[2], position[0])
        c[0] = 128;
        c[1] = 128;
        c[2] = 128;
        c[3] = mm_data.alpha * 80 / 30;
        MM_VERTEX(0).rgbaq = MM_RGBAQ(c, one);
        MM_VERTEX(1).rgbaq = MM_RGBAQ(c, one);
        MM_VERTEX(2).rgbaq = MM_RGBAQ(c, one);
        q += sizeof(MiniMapFan);
    }

    /* ring: quad strip between 0.9 and 1.0 of the radius */
    base4 = map_u_buff4[MM_BUFFER];
    ee_vu0_sincos(0.0f, &s, &co);
    v[1].v[0] = pos[0] + s * mini_map_data[mm_data.size][0] * 0.5f * 0.9f;
    v[1].v[1] = pos[1] + co * mini_map_data[mm_data.size][0] * 0.5f * 0.9f * 0.5f;
    v[3].v[0] = pos[0] + s * mini_map_data[mm_data.size][0] * 0.5f;
    v[1].v[2] = 0.0f;
    v[3].v[2] = 0.0f;
    v[1].v[3] = 1.0f;
    v[3].v[1] = pos[1] + co * mini_map_data[mm_data.size][0] * 0.5f * 0.5f;
    v[3].v[3] = 1.0f;
    q = (unsigned char *)((MiniMapStripPacket *)base4)->strip;
    for (i = 0; i < 32; i++) {
        ee_copy16(&v[0], &v[1]);
        ee_copy16(&v[2], &v[3]);
        ee_vu0_sincos((i + 1) * 6.2831855f / 32.0f, &s, &co);
        {
            float radius = mini_map_data[mm_data.size][0];
            v[1].v[2] = 0;
            v[1].v[3] = 1.0f;
            v[3].v[2] = 0;
            v[1].v[0] = pos[0] + s * radius * 0.5f * 0.9f;
            v[1].v[1] = pos[1] + co * radius * 0.5f * 0.9f * 0.5f;
            v[3].v[3] = 1.0f;
            v[3].v[0] = pos[0] + s * radius * 0.5f;
            v[3].v[1] = pos[1] + co * radius * 0.5f * 0.5f;
        }
        MM_XYZ(0, &v[0])
        MM_XYZ(1, &v[1])
        MM_XYZ(2, &v[2])
        MM_XYZ(3, &v[3])
        q += sizeof(MiniMapStrip);
    }

    ee_vu0_sincos(0.0f, &s, &co);
    v[1].v[1] = -co * 10.0f * 0.9f;
    v[1].v[2] = 0.0f;
    q = (unsigned char *)((MiniMapStripPacket *)base4)->strip;
    v[1].v[3] = 1.0f;
    v[3].v[3] = 1.0f;
    v[1].v[0] = s * 10.0f * 0.9f;
    v[3].v[0] = s * 10.0f;
    v[3].v[1] = -co * 10.0f;
    v[3].v[2] = 0.0f;
    for (i = 0; i < 32; i++) {
        ee_copy16_nomem(&v[0], &v[1]);
        ee_copy16_nomem(&v[2], &v[3]);
        ee_vu0_sincos_nomem((i + 1) * 6.2831855f / 32.0f, &s, &co);
        v[1].v[2] = 0;
        v[1].v[3] = 1.0f;
        v[3].v[2] = 0;
        v[3].v[3] = 1.0f;
        v[1].v[1] = -co * 10.0f * 0.9f;
        v[3].v[1] = -co * 10.0f;
        v[3].v[0] = s * 10.0f;
        v[1].v[0] = s * 10.0f * 0.9f;
        MM_UV(0, &v[0], position[0])
        MM_UV(1, &v[1], position[0])
        MM_UV(2, &v[2], position[0])
        MM_UV(3, &v[3], position[0])
        c[0] = 128;
        c[1] = 128;
        c[2] = 128;
        c[3] = mm_data.alpha * 80 / 30;
        MM_VERTEX(0).rgbaq = MM_RGBAQ(c, one);
        MM_VERTEX(1).rgbaq = MM_RGBAQ(c, one);
        c[3] = 0;
        MM_VERTEX(2).rgbaq = MM_RGBAQ(c, one);
        MM_VERTEX(3).rgbaq = MM_RGBAQ(c, one);
        q += sizeof(MiniMapStrip);
    }
}
