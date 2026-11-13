#include "017_minimap.h"
/* minimap.c: init_minimap - minimap state, map texture and all draw-list packet buffers.
   First draft (wave6/big7b, from m2c): packet layouts are written through byte offsets. */

typedef struct MapFileSec { int sec, size, pad[2]; } MapFileSec;
typedef struct MiniColor { unsigned char r, g, b, a; } MiniColor;
extern MapFileSec map_file_sec[];
extern unsigned char maindata[];
extern unsigned char group_info[][0x50];
extern unsigned char *unit_group;
extern u64 sprt_tex0;
extern u64 GT_TAG[2], GT3_TAG[2], FL3_TAG[2], SPTEX_TAG[2];
extern void *sec_read(int, int, int);
extern u64 load_tim(void *, int, int, int, int, int);
extern void free(void *);
extern void SetAlphaEnv(void *, int, int, int, int, int);
extern void init_gourtex(void *, u64, int);
extern void init_gourtex3(void *, u64, int);
extern void init_spritex(void *, u64, int);
extern void init_flat3(void *, int);

typedef unsigned int u128 __attribute__((mode(TI)));
#define P8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
#define MM_HEADER(p, vif, t0, t1) \
    (P32(p, 0) = 0x11000000, P32(p, 4) = 0, P32(p, 8) = 0, P32(p, 12) = (vif), \
     P64(p, 16) = (t0), P64(p, 24) = (t1))

static __inline__ void mm_uv(void *p, int a, int b, int c, int d, MiniFixed *f)
{
    P16(p, a) = f->h[0];
    P16(p, b) = f->h[2];
    P16(p, c) = f->h[4];
    P16(p, d) = f->h[6];
}

static __inline__ void mm_flat3(unsigned char *blk, int k)
{
    MiniColor c;
    u64 rgba;

    MM_HEADER(blk, 0x50000005, FL3_TAG[0] + 1, FL3_TAG[1]);
    init_flat3(blk + 32, 1);
    P32(blk + 32, 0) = 0x34b;
    c.r = 0;
    c.g = k == 0 ? 0x60 : 0xff;
    c.b = 0;
    c.a = 0x80;
    rgba = (u64)c.r | ((u64)c.g << 8) | ((u64)c.b << 16) | ((u64)c.a << 24) | (1ULL << 32);
    P64(blk + 32, 8) = rgba;
    P64(blk + 32, 0x18) = rgba;
    P64(blk + 32, 0x28) = rgba;
}

void init_minimap(void)
{
    MiniVector v;
    MiniFixed f;
    u64 tim, tex0;
    void *data;
    unsigned char *p, *blk;
    int i, j, k, side;

    mm_data.toggle = 1;
    mm_data.enabled = 0;
    mm_data.alpha = 30;
    mm_data.visible = 1;
    mm_data.size = 0;
    mm_data.buffer = 0;
    mm_data.force = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 2; j++)
            mm_data.xy[i][j] = 0;
    if (maindata[0x3e91] == 6 && *(int *)&maindata[0x3e98] == 0)
        data = sec_read(map_file_sec[8].sec, map_file_sec[8].size, 1);
    else
        data = sec_read(map_file_sec[maindata[0x3e91]].sec, map_file_sec[maindata[0x3e91]].size, 1);
    tim = load_tim(data, 0, 0, 1, 296, 0);
    free(data);
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[436] >> 6) << 37);

    for (p = m_a_env_on[0]; p < m_a_env_on[2]; p += 160) {
        *(u128 *)(p + 16) = 0;
        P64(p, 24) = (P64(p, 24) & ~0xfULL) | 0xe;
        P64(p, 16) = (((P64(p, 16) & ~0x7fffULL) | 8 | 0x8000) & (~0ULL >> 4)) | (1ULL << 60);
        P32(p, 0) = 0x11000000;
        P32(p, 4) = 0;
        P32(p, 8) = 0;
        P32(p, 12) = 0x50000009;
        SetAlphaEnv(p + 32, 2, 0x80, 0x80, 1, -0x8000);
        P64(p + 32, 0x40) = 1;
        P64(p + 32, 0x48) = 0x45;
        P64(p + 32, 0x50) = 0x1213030212130302ULL;
        P64(p + 32, 0x58) = 0x44;
        P64(p + 32, 0x68) = 9;
        P64(p + 32, 0x70) = 0x61;
        P64(p + 32, 0x78) = 0x15;
        P64(p + 32, 0x60) = 0;
    }

    for (side = 0; side < 2; side++) {
        MapBuffer *buf = &map_buff[side];
        MM_HEADER(buf, 0x50000701, GT_TAG[0] + 0x100, (GT_TAG[1] & ~0xfULL) | 7);
        blk = (unsigned char *)buf->sprite;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                init_gourtex(blk, tim, 1);
                v.v[0] = i * 9.875f + 769.0f;
                v.v[1] = j * 9.875f + 1.0f;
                v.v[2] = (i + 1) * 9.875f + 769.0f;
                v.v[3] = v.v[1];
                sceVu0FTOI4Vector(&f, &v);
                mm_uv(blk, 0x18, 0x1a, 0x30, 0x32, &f);
                v.v[1] = (j + 1) * 9.875f + 1.0f;
                v.v[3] = v.v[1];
                sceVu0FTOI4Vector(&f, &v);
                mm_uv(blk, 0x48, 0x4a, 0x60, 0x62, &f);
                P64(blk, 0x10) = 0x150808080ULL;
                P64(blk, 0x28) = 0x150808080ULL;
                P64(blk, 0x40) = 0x150808080ULL;
                P64(blk, 0x58) = 0x150808080ULL;
                blk += 0x70;
            }
        }
    }

    pgroup_buff.visible = 1;
    pgroup_buff.timer = 0;
    pgroup_buff.info = group_info[*(int *)&maindata[0x3e38]];
    for (i = 0; i < 2; i++)
        for (k = 0; k < 2; k++)
            mm_flat3(pgroup_buff.packet + i * 0xc0 + k * 0x60, k);

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 255; i++) {
            GroupBuff *g = &group_buff[side][i];
            g->visible = 1;
            g->timer = 0;
            g->info = group_info[side * 255 + i];
            for (blk = g->packet; blk < g->packet + 0xc0; blk += 0x60) {
                MM_HEADER(blk, 0x50000005, SPTEX_TAG[0] + 1, (SPTEX_TAG[1] & ~0xfULL) | 7);
                init_spritex(blk + 32, tex0, 1);
                v.v[0] = 168.0f; v.v[1] = 240.0f; v.v[2] = 184.0f; v.v[3] = 256.0f;
                sceVu0FTOI4Vector(&f, &v);
                mm_uv(blk + 32, 0x18, 0x1a, 0x28, 0x2a, &f);
                P64(blk + 32, 0x10) = 0x140808080ULL;
            }
        }
    }

    for (side = 0; side < 2; side++) {
        p = map_u_buff[side];
        MM_HEADER(p, 0x500000c1, GT3_TAG[0] + 0x20, (GT3_TAG[1] & ~0xfULL) | 7);
        for (blk = p + 32, i = 0; i < 32; i++, blk += 0x60)
            init_gourtex3(blk, tim, 1);
    }
    for (side = 0; side < 2; side++) {
        p = map_u_buff4[side];
        MM_HEADER(p, 0x500000e1, GT_TAG[0] + 0x20, (GT_TAG[1] & ~0xfULL) | 7);
        for (blk = p + 32, i = 0; i < 32; i++, blk += 0x70)
            init_gourtex(blk, tim, 1);
    }

    player_buff.unit = (MiniUnit *)(unit_group + 0xbbe00);
    for (i = 0; i < 2; i++)
        for (k = 0; k < 2; k++)
            mm_flat3(player_buff.packet + i * 0xc0 + k * 0x60, k);

    for (i = 0; i < 8; i++) {
        UnitBuff *u = &player_buff_child[i];
        u->unit = (MiniUnit *)(unit_group + i * 0x250 + 0xbc050);
        for (blk = u->packet; blk < u->packet + 0xc0; blk += 0x60) {
            MM_HEADER(blk, 0x50000005, SPTEX_TAG[0] + 1, (SPTEX_TAG[1] & ~0xfULL) | 7);
            init_spritex(blk + 32, tex0, 1);
            P64(blk + 32, 0x10) = 0x160004000ULL;
            v.v[0] = 168.0f; v.v[1] = 240.0f; v.v[2] = 184.0f; v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            mm_uv(blk + 32, 0x18, 0x1a, 0x28, 0x2a, &f);
        }
    }
    for (i = 0; i < 324; i++) {
        UnitBuff *u = &unit_buff[i];
        for (blk = u->packet; blk < u->packet + 0xc0; blk += 0x60) {
            MM_HEADER(blk, 0x50000005, SPTEX_TAG[0] + 1, (SPTEX_TAG[1] & ~0xfULL) | 7);
            init_spritex(blk + 32, tex0, 1);
            v.v[0] = 168.0f; v.v[1] = 240.0f; v.v[2] = 184.0f; v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            mm_uv(blk + 32, 0x18, 0x1a, 0x28, 0x2a, &f);
        }
    }
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 8; i++) {
            for (k = 0; k < 3; k++) {
                FocusBuff *fb = &focus_buff[side][i][k];
                fb->active = 0;
                fb->z = 0.0f;
                fb->x = 0.0f;
                fb->timer = 0;
                for (blk = fb->packet; blk < fb->packet + 0xc0; blk += 0x60) {
                    MM_HEADER(blk, 0x50000005, SPTEX_TAG[0] + 1, (SPTEX_TAG[1] & ~0xfULL) | 7);
                    init_spritex(blk + 32, tex0, 1);
                    P64(blk + 32, 0x10) = ((u64)((k << 7) / 3) << 24) | 0x140408040ULL;
                    v.v[0] = 448.0f; v.v[1] = 48.0f; v.v[2] = 512.0f; v.v[3] = 112.0f;
                    sceVu0FTOI4Vector(&f, &v);
                    mm_uv(blk + 32, 0x18, 0x1a, 0x28, 0x2a, &f);
                }
            }
        }
    }
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[432] >> 6) << 37);
    for (side = 0; side < 2; side++) {
        blk = (unsigned char *)&compass[side];
        MM_HEADER(blk, 0x50000008, GT_TAG[0] + 1, (GT_TAG[1] & ~0xfULL) | 7);
        init_gourtex(blk + 32, tex0, 1);
        v.v[0] = 480.0f; v.v[1] = 176.0f; v.v[2] = 512.0f; v.v[3] = 208.0f;
        sceVu0FTOI4Vector(&f, &v);
        P16(blk + 32, 0x32) = f.h[2];
        P16(blk + 32, 0x48) = f.h[0];
        P16(blk + 32, 0x60) = f.h[4];
        P16(blk + 32, 0x62) = f.h[6];
        P16(blk + 32, 0x18) = f.h[0];
        P16(blk + 32, 0x1a) = f.h[2];
        P16(blk + 32, 0x30) = f.h[4];
        P16(blk + 32, 0x4a) = f.h[6];
    }
}
