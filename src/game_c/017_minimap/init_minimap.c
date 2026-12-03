#define m_a_env_on mm_env_bytes
#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: the focus sprite and the compass come from other places in the texture page. */
#define MM_FOCUS_X0 256.0f
#define MM_FOCUS_Y0 104.0f
#define MM_FOCUS_X1 320.0f
#define MM_FOCUS_Y1 168.0f
#define MM_COMPASS_X0 224.0f
#define MM_COMPASS_Y0 160.0f
#define MM_COMPASS_X1 256.0f
#define MM_COMPASS_Y1 192.0f
#else
#define MM_FOCUS_X0 448.0f
#define MM_FOCUS_Y0 48.0f
#define MM_FOCUS_X1 512.0f
#define MM_FOCUS_Y1 112.0f
#define MM_COMPASS_X0 480.0f
#define MM_COMPASS_Y0 176.0f
#define MM_COMPASS_X1 512.0f
#define MM_COMPASS_Y1 208.0f
#endif
#include "017_minimap.h"
#undef m_a_env_on
#include "042_maindata.h"
/* minimap.c: init_minimap - minimap state, map texture and all draw-list packet buffers.
   i is the packet page everywhere, j and k count the rest; the three counters are shared by all loops. */

typedef struct MapFileSec { int sec, size, pad[2]; } MapFileSec;
typedef struct MiniColor { unsigned char r, g, b, a; } MiniColor;
extern MapFileSec map_file_sec[9];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the battle unit's pointers and 64-bit alignments, as every view of it has them (m64_views.py) */
typedef struct MiniPlayer { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); MiniUnit unit; unsigned char pad1d[0x70 - sizeof(MiniUnit)];
    void *dw2_p70, *dw2_p74, *dw2_p78, *dw2_p7c, *dw2_p80, *dw2_p84, *dw2_p88; unsigned char dw2_pad_8c[4];
    char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_pad_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad_90_120[128];
    char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_1a0[0x5c];
    void *dw2_p1fc; unsigned char dw2_pad_200[0x1c]; void *dw2_p21c; unsigned char dw2_pad_220[0x30]; } MiniPlayer;
#else
typedef struct MiniPlayer { MiniUnit unit; unsigned char pad1d[0x250 - sizeof(MiniUnit)]; } MiniPlayer;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct MiniUnits { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); MiniPlayer unit[9]; unsigned char side, leader; short index; char pad14d4[8]; unsigned char *data; } MiniUnits;
#else
typedef struct MiniUnits { MiniPlayer unit[9]; unsigned char side, leader; short index; char pad14d4[8]; unsigned char *data; } MiniUnits;
#endif
extern MiniUnits *unit_group;
extern u64 sprt_tex0;
extern u64 GT_TAG[2], GT3_TAG[2], FL3_TAG[2], SPTEX_TAG[2];
extern void *sec_read(int, int);
extern u64 load_tim(unsigned int *, unsigned short, unsigned short, int, int, int);
extern void free(void *);
extern int SetAlphaEnv(u64 *packet, int mode, unsigned char ta1, unsigned char ta0, int context);
extern void init_gourtex(void *, u64, int);
extern void init_gourtex3(void *, u64, int);
extern void init_spritex(void *, u64, int);
extern void init_flat3(void *, int);

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct MiniGifTag {
    u64 NLOOP:15, EOP:1, pad16:16, id:14, PRE:1, PRIM:11, FLG:2, NREG:4;
    u64 REGS0:4, REGS1:4, REGS2:4, REGS3:4, REGS4:4, REGS5:4, REGS6:4, REGS7:4,
        REGS8:4, REGS9:4, REGS10:4, REGS11:4, REGS12:4, REGS13:4, REGS14:4, REGS15:4;
} MiniGifTag;
/* m_a_env_on[i]: VIF header, GIF tag (A+D), alpha environment registers */
typedef union MiniTag { MiniGifTag b; u128 q; } MiniTag;
typedef struct MiniEnv { unsigned int vif[4]; MiniTag tag; u64 data[16]; } MiniEnv;
extern MiniEnv m_a_env_on[2];
#define ENV m_a_env_on
#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a block's VIF quadword and GIF tag are not written: draw_minimap's recorders (mm_env, mm_quads, mm_marker)
   read the words after them by field and say the tags as calls */
#define MM_HEADER(p, vif, t0, t1) ((void)(p))
#else
#define MM_HEADER(p, vif, t0, t1) \
    (P32(p, 0) = 0x11000000, P32(p, 4) = 0, P32(p, 8) = 0, P32(p, 12) = (vif), \
     P64(p, 16) = (t0), P64(p, 24) = (t1))
#endif

#define MM_UV(p, a, b, c, d) \
    (P16(p, a) = f.h[0], P16(p, b) = f.h[2], P16(p, c) = f.h[4], P16(p, d) = f.h[6])
#define MM_RGBAQ(c) \
    ((u64)(c).r | ((u64)(c).g << 8) | ((u64)(c).b << 16) | ((u64)(c).a << 24) | ((u64)1 << 32))
#define MM_SPTEX_HEADER(blk) \
    MM_HEADER(blk, 0x50000005, SPTEX_TAG[0] + 1, (SPTEX_TAG[1] & ~0xfULL) | 7)
#define MM_FLAT3(blk, k) \
    { \
        MM_HEADER(blk, 0x50000005, FL3_TAG[0] + 1, FL3_TAG[1]); \
        q = blk + 32; \
        init_flat3(q, 1); \
        P64(q, 0) = 0x34b; \
        if ((k) == 0) { \
            c.r = 0; c.g = 0x60; c.b = 0; \
        } else { \
            c.r = 0; c.g = 0xff; c.b = 0; \
        } \
        c.a = 0x80; \
        P64(q, 8) = MM_RGBAQ(c); \
        P64(q, 0x18) = MM_RGBAQ(c); \
        P64(q, 0x28) = MM_RGBAQ(c); \
    }

void init_minimap(void)
{
    MiniVector v;
    MiniFixed f;
    MiniColor c;
    u64 tim, tex0;
    void *data;
    unsigned char *blk, *q, *p;
    float *xy;
    GroupBuff *g;
    UnitBuff *u;
    FocusBuff *fb;
    int i, j, k, l;

    mm_data.toggle = 1;
    mm_data.size = 0;
    mm_data.enabled = 0;
    mm_data.alpha = 30;
    mm_data.buffer = 0;
    mm_data.visible = 1;
    mm_data.force = 0;
    for (i = 0; i < 8; i++) {
        /* FAKEMATCH: the second counter keeps loop.c from reversing the store loop in its first pass. */
        for (j = 0, l = 0; j < 2; j++, l++)
            mm_data.xy[i][j] = 0.0f;
    }
    if (maindata.scenario == 6 && maindata.swap == 0)
        data = sec_read(map_file_sec[8].sec, map_file_sec[8].size);
    else
        data = sec_read(map_file_sec[maindata.scenario].sec, map_file_sec[maindata.scenario].size);
    tim = load_tim(data, 0, 0, 1, 296, 0);
    free(data);
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[436] >> 6) << 37);

    for (i = 0; i < 2; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (mm_env records the eight pairs after them) */
#else
        ENV[i].tag.q = (u128){0};
        ENV[i].vif[0] = 0x11000000;
        ENV[i].vif[1] = 0;
        ENV[i].vif[2] = 0;
        ENV[i].vif[3] = 0x50000009;
        ENV[i].tag.b.NLOOP = 8;
        ENV[i].tag.b.EOP = 1;
        ENV[i].tag.b.NREG = 1;
        ENV[i].tag.b.REGS0 = 0xe;
#endif
        SetAlphaEnv(ENV[i].data, 2, 0x80, 0x80, 1);
        ENV[i].data[8] = 1;
        ENV[i].data[9] = 0x45;
        ENV[i].data[10] = 0x1213030212130302ULL;
        ENV[i].data[11] = 0x44;
        ENV[i].data[13] = 9;
        ENV[i].data[12] = 0;
        ENV[i].data[14] = 0x61;
        ENV[i].data[15] = 0x15;
    }

    for (i = 0; i < 2; i++) {
        MapBuffer *buf = &map_buff[i];
        unsigned char *blk;
        MM_HEADER(buf, 0x50000701, GT_TAG[0] + 0x100, (GT_TAG[1] & ~0xfULL) | 7);
        blk = (unsigned char *)buf->sprite;
        for (j = 0; j < 16; j++) {
            for (k = 0; k < 16; k++) {
                init_gourtex(blk, tim, 1);
                v.v[0] = j * 9.875f + 769.0f;
                v.v[1] = k * 9.875f + 1.0f;
                v.v[3] = k * 9.875f + 1.0f;
                v.v[2] = (j + 1) * 9.875f + 769.0f;
                sceVu0FTOI4Vector(&f, &v);
                {
                    unsigned short left_u = f.h[0], left_v = f.h[2];
                    unsigned short right_u = f.h[4], right_v = f.h[6];
                    P16(blk, 0x18) = left_u;
                    P16(blk, 0x1a) = left_v;
                    P16(blk, 0x30) = right_u;
                    P16(blk, 0x32) = right_v;
                }
                v.v[1] = (k + 1) * 9.875f + 1.0f;
                v.v[0] = j * 9.875f + 769.0f;
                v.v[2] = (j + 1) * 9.875f + 769.0f;
                v.v[3] = (k + 1) * 9.875f + 1.0f;
                sceVu0FTOI4Vector(&f, &v);
                {
                    unsigned short left_u = f.h[0], left_v = f.h[2];
                    unsigned short right_u = f.h[4], right_v = f.h[6];
                    P16(blk, 0x48) = left_u;
                    P16(blk, 0x4a) = left_v;
                    P16(blk, 0x60) = right_u;
                    P16(blk, 0x62) = right_v;
                }
                P64(blk, 0x10) = 0x150808080ULL;
                P64(blk, 0x28) = 0x150808080ULL;
                P64(blk, 0x40) = 0x150808080ULL;
                P64(blk, 0x58) = 0x150808080ULL;
                blk += 0x70;
            }
        }
    }

    pgroup_buff.info = &group_info[0][maindata.leader];
    pgroup_buff.timer = 0;
    pgroup_buff.visible = 1;
    blk = pgroup_buff.packet;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            MM_FLAT3(blk, j);
            blk += 0x60;
        }
    }

    g = group_buff[0];
    for (j = 0; j < 2; j++) {
        for (k = 0; k < 255; k++) {
            g->visible = 1;
            g->timer = 0;
            g->info = &group_info[j][k];
            for (i = 0; i < 2; i++) {
                unsigned char *h = g->packet + i * 0x60, *q = h;
                MM_SPTEX_HEADER(h); q += 32;
                init_spritex(q, tex0, 1);
                v.v[0] = 168.0f;
                v.v[1] = 240.0f;
                v.v[2] = 184.0f;
                v.v[3] = 256.0f;
                sceVu0FTOI4Vector(&f, &v);
                MM_UV(q, 0x18, 0x1a, 0x28, 0x2a);
                P64(q, 0x10) = 0x140808080ULL;
            }
            g++;
        }
    }

    p = map_u_buff[0];
    for (i = 0; i < 2; i++) {
        MM_HEADER(p, 0x500000c1, GT3_TAG[0] + 0x20, (GT3_TAG[1] & ~0xfULL) | 7);
        for (j = 0; j < 32; j++)
            init_gourtex3(p + 32 + j * 0x60, tim, 1);
        p += sizeof(map_u_buff[0]);
    }
    p = map_u_buff4[0];
    for (i = 0; i < 2; i++) {
        MM_HEADER(p, 0x500000e1, GT_TAG[0] + 0x20, (GT_TAG[1] & ~0xfULL) | 7);
        for (j = 0; j < 32; j++)
            init_gourtex(p + 32 + j * 0x70, tim, 1);
        p += sizeof(map_u_buff4[0]);
    }

    player_buff.unit = &unit_group[144].unit[0].unit;
    blk = player_buff.packet;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            MM_FLAT3(blk, j);
            blk += 0x60;
        }
    }

    u = player_buff_child;
    for (j = 0; j < 8; j++) {
        u->unit = &unit_group[144].unit[j + 1].unit;
        /* FAKEMATCH: two dead sets keep the loop above the limit at which loop.c hoists 0x250. */
        l = j;
        l = j + 5;
        for (i = 0; i < 2; i++) {
            unsigned char *h = u->packet + i * 0x60, *q = h;
            MM_SPTEX_HEADER(h); q += 32;
            init_spritex(q, tex0, 1);
            P64(q, 0x10) = 0x160004000ULL;
            v.v[0] = 168.0f;
            v.v[1] = 240.0f;
            v.v[2] = 184.0f;
            v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            MM_UV(q, 0x18, 0x1a, 0x28, 0x2a);
        }
        u++;
    }
    u = unit_buff;
    for (j = 0; j < 324; j++) {
        for (i = 0; i < 2; i++) {
            unsigned char *h = u->packet + i * 0x60, *q = h;
            MM_SPTEX_HEADER(h); q += 32;
            init_spritex(q, tex0, 1);
            v.v[0] = 168.0f;
            v.v[1] = 240.0f;
            v.v[2] = 184.0f;
            v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            MM_UV(q, 0x18, 0x1a, 0x28, 0x2a);
        }
        u++;
    }
    fb = focus_buff[0][0];
    for (l = 0; l < 2; l++) {
        for (k = 0; k < 8; k++) {
            for (j = 0; j < 3; j++) {
                int n = 3;
                fb->active = 0;
                fb->x = fb->z = 0.0f;
                fb->timer = 0;
                for (i = 0; i < 2; i++) {
                    unsigned char *h = fb->packet + i * 0x60, *q = h;
                    MM_SPTEX_HEADER(h); q += 32;
                    init_spritex(q, tex0, 1);
                    P64(q, 0x10) = ((u64)((j << 7) / n) << 24) | 0x100408040ULL;
                    v.v[0] = MM_FOCUS_X0;
                    v.v[1] = MM_FOCUS_Y0;
                    v.v[2] = MM_FOCUS_X1;
                    v.v[3] = MM_FOCUS_Y1;
                    sceVu0FTOI4Vector(&f, &v);
                    MM_UV(q, 0x18, 0x1a, 0x28, 0x2a);
                }
                fb++;
            }
        }
    }
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[432] >> 6) << 37);
    {
    unsigned char *h = (unsigned char *)compass, *q;
    for (i = 0; i < 2; i++) {
        MM_HEADER(h, 0x50000008, GT_TAG[0] + 1, (GT_TAG[1] & ~0xfULL) | 7);
        q = h + 32;
        init_gourtex(q, tex0, 1);
        v.v[0] = MM_COMPASS_X0;
        v.v[1] = MM_COMPASS_Y0;
        v.v[2] = MM_COMPASS_X1;
        v.v[3] = MM_COMPASS_Y1;
        sceVu0FTOI4Vector(&f, &v);
        P16(q, 0x18) = f.h[0];
        P16(q, 0x1a) = f.h[2];
        P16(q, 0x30) = f.h[4];
        P16(q, 0x32) = f.h[2];
        P16(q, 0x48) = f.h[0];
        P16(q, 0x4a) = f.h[6];
        P16(q, 0x60) = f.h[4];
        P16(q, 0x62) = f.h[6];
        /* FAKEMATCH: three dead reads keep the loop above the limit at which the tag mask moves in pass 1. */
        l = c.r;
        l = c.g;
        l = c.b;
        h += sizeof(compass[0]);
    }
    }
}
