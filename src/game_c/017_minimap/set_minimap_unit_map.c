#include "017_minimap.h"
/* minimap.c: set_minimap_unit_map - circular unit map: filled disc and ring (map texture
   coordinates) as 32-segment triangle fan and quad strip. */

#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
typedef struct MiniIVector { int v[4]; } MiniIVector __attribute__((aligned(16)));
typedef struct MiniPlayer { unsigned char pad[416]; float x, pad1a4, z; } MiniPlayer;
typedef union MiniQ { float f; unsigned int i; } MiniQ;

#define MM_XYZ(o, src) \
    sceVu0FTOI4Vector((MiniFixed *)&f, src); \
    P16(q, (o)) = f.v[0]; \
    P16(q, (o) + 2) = f.v[1]; \
    P32(q, (o) + 4) = 0xffff;
#define MM_UV(o, src) \
    sceVu0ApplyMatrix(&w, &m, src); \
    w.v[0] = ((MiniPlayer *)player_buff.unit)->x * 1.975f / 1000.0f + 769.0f + w.v[0]; \
    w.v[1] = ((MiniPlayer *)player_buff.unit)->z * 1.975f / 1000.0f + 1.0f + w.v[1]; \
    sceVu0FTOI4Vector((MiniFixed *)&f, &w); \
    P16(q, (o)) = f.v[0]; \
    P16(q, (o) + 2) = f.v[1];
#define MM_RGBAQ(c, q) \
    ((u64)(c)[0] | ((u64)(c)[1] << 8) | ((u64)(c)[2] << 16) | ((u64)(c)[3] << 24) | ((u64)(q).i << 32))

void set_minimap_unit_map(float *pos, float angle)
{
    unsigned short c[4];
    MiniIVector f;
    MiniVector w;
    MiniVector v[4];
    MiniMatrix m;
    unsigned char *base, *base4, *q;
    float r;
    float s, co;
    MiniQ one;
    int i;

    one.f = 1.0f;
    base = map_u_buff[MM_BUFFER];
    ee_unit_matrix(&m);
    ee_vu0_rot_matrix_z(&m, &m, angle);

    /* disc: triangle fan around the player */
    v[0].v[0] = pos[0];
    v[0].v[1] = pos[1];
    v[0].v[2] = 0;
    v[0].v[3] = 1.0f;
    ee_vu0_sincos(v[0].v[2], &s, &co);
    r = mini_map_data[mm_data.size][0];
    v[2].v[0] = pos[0] + s * r * 0.5f * 0.9f;
    v[2].v[1] = pos[1] + co * r * 0.5f * 0.9f * 0.5f;
    v[2].v[2] = v[0].v[2];
    v[2].v[3] = 1.0f;
    q = base + 32;
    for (i = 0; i < 32;) {
        ee_copy16(&v[1], &v[2]);
        i++;
        ee_vu0_sincos(i * 6.2831855f / 32.0f, &s, &co);
        r = mini_map_data[mm_data.size][0];
        v[2].v[2] = 0;
        v[2].v[3] = 1.0f;
        v[2].v[0] = pos[0] + s * r * 0.5f * 0.9f;
        v[2].v[1] = pos[1] + co * r * 0.5f * 0.9f * 0.5f;
        MM_XYZ(32, &v[0])
        MM_XYZ(56, &v[1])
        MM_XYZ(80, &v[2])
        q += 0x60;
    }

    v[0].v[0] = 0;
    v[0].v[1] = 0;
    v[0].v[2] = 0;
    v[0].v[3] = 1.0f;
    ee_vu0_sincos(v[0].v[0], &s, &co);
    v[2].v[0] = s * 10.0f * 0.9f;
    v[2].v[1] = -co * 10.0f * 0.9f;
    v[2].v[2] = v[0].v[0];
    v[2].v[3] = 1.0f;
    q = base + 32;
    for (i = 0; i < 32;) {
        ee_copy16(&v[1], &v[2]);
        i++;
        ee_vu0_sincos(i * 6.2831855f / 32.0f, &s, &co);
        v[2].v[2] = 0;
        v[2].v[3] = 1.0f;
        v[2].v[0] = s * 10.0f * 0.9f;
        v[2].v[1] = -co * 10.0f * 0.9f;
        MM_UV(24, &v[0])
        MM_UV(48, &v[1])
        MM_UV(72, &v[2])
        c[0] = 128;
        c[1] = 128;
        c[2] = 128;
        c[3] = mm_data.alpha * 80 / 30;
        P64(q, 16) = MM_RGBAQ(c, one);
        P64(q, 40) = MM_RGBAQ(c, one);
        P64(q, 64) = MM_RGBAQ(c, one);
        q += 0x60;
    }

    /* ring: quad strip between 0.9 and 1.0 of the radius */
    base4 = map_u_buff4[MM_BUFFER];
    ee_vu0_sincos(0.0f, &s, &co);
    r = mini_map_data[mm_data.size][0];
    v[3].v[2] = 0.0f;
    v[1].v[2] = 0.0f;
    v[1].v[3] = 1.0f;
    v[3].v[3] = 1.0f;
    v[3].v[0] = pos[0] + s * r * 0.5f;
    v[3].v[1] = pos[1] + co * r * 0.5f * 0.5f;
    v[1].v[0] = pos[0] + s * r * 0.5f * 0.9f;
    v[1].v[1] = pos[1] + co * r * 0.5f * 0.9f * 0.5f;
    q = base4 + 32;
    for (i = 0; i < 32;) {
        ee_copy16(&v[0], &v[1]);
        ee_copy16(&v[2], &v[3]);
        i++;
        ee_vu0_sincos(i * 6.2831855f / 32.0f, &s, &co);
        r = mini_map_data[mm_data.size][0];
        v[1].v[2] = 0;
        v[1].v[3] = 1.0f;
        v[3].v[2] = 0;
        v[3].v[3] = 1.0f;
        v[3].v[0] = pos[0] + s * r * 0.5f;
        v[3].v[1] = pos[1] + co * r * 0.5f * 0.5f;
        v[1].v[0] = pos[0] + s * r * 0.5f * 0.9f;
        v[1].v[1] = pos[1] + co * r * 0.5f * 0.9f * 0.5f;
        MM_XYZ(32, &v[0])
        MM_XYZ(56, &v[1])
        MM_XYZ(80, &v[2])
        MM_XYZ(104, &v[3])
        q += 0x70;
    }

    ee_vu0_sincos(0.0f, &s, &co);
    v[1].v[0] = s * 10.0f * 0.9f;
    v[1].v[1] = -co * 10.0f * 0.9f;
    v[3].v[0] = s * 10.0f;
    v[3].v[1] = -co * 10.0f;
    v[3].v[2] = 0.0f;
    v[1].v[2] = 0.0f;
    v[1].v[3] = 1.0f;
    v[3].v[3] = 1.0f;
    q = base4 + 32;
    for (i = 0; i < 32;) {
        ee_copy16(&v[0], &v[1]);
        ee_copy16(&v[2], &v[3]);
        i++;
        ee_vu0_sincos(i * 6.2831855f / 32.0f, &s, &co);
        v[1].v[2] = 0;
        v[1].v[3] = 1.0f;
        v[3].v[2] = 0;
        v[3].v[3] = 1.0f;
        v[3].v[0] = s * 10.0f;
        v[3].v[1] = -co * 10.0f;
        v[1].v[0] = s * 10.0f * 0.9f;
        v[1].v[1] = -co * 10.0f * 0.9f;
        MM_UV(24, &v[0])
        MM_UV(48, &v[1])
        MM_UV(72, &v[2])
        MM_UV(96, &v[3])
        c[0] = 128;
        c[1] = 128;
        c[2] = 128;
        c[3] = mm_data.alpha * 80 / 30;
        P64(q, 16) = MM_RGBAQ(c, one);
        P64(q, 40) = MM_RGBAQ(c, one);
        c[3] = 0;
        P64(q, 64) = MM_RGBAQ(c, one);
        P64(q, 88) = MM_RGBAQ(c, one);
        q += 0x70;
    }
}
