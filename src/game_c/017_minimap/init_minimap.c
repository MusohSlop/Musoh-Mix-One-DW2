#include "017_minimap.h"
#include "042_maindata.h"
/* minimap.c: init_minimap - minimap state, map texture and all draw-list packet buffers.
   First draft (wave6/big7b, from m2c): packet layouts are written through byte offsets. */

typedef struct MapFileSec { int sec, size, pad[2]; } MapFileSec;
typedef struct MiniColor { unsigned char r, g, b, a; } MiniColor;
extern MapFileSec map_file_sec[9];
extern unsigned char *unit_group;
extern u64 sprt_tex0;
extern u64 GT_TAG[2], GT3_TAG[2], FL3_TAG[2], SPTEX_TAG[2];
extern void *sec_read(int, int, int);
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
typedef struct MiniEnv { unsigned int vif[4]; MiniGifTag tag; u64 data[16]; } MiniEnv;
#define P8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define P16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define P32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define P64(p, o) (*(u64 *)((char *)(p) + (o)))
#define MM_HEADER(p, vif, t0, t1) \
    (P32(p, 0) = 0x11000000, P32(p, 4) = 0, P32(p, 8) = 0, P32(p, 12) = (vif), \
     P64(p, 16) = (t0), P64(p, 24) = (t1))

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
    MiniEnv *e;
    int i, j, k, l;

    mm_data.toggle = 1;
    mm_data.size = 0;
    mm_data.enabled = 0;
    mm_data.alpha = 30;
    mm_data.buffer = 0;
    mm_data.visible = 1;
    mm_data.force = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 2; j++)
            mm_data.xy[i][j] = 0.0f;
    }
    if (maindata.scenario == 6 && maindata.swap == 0)
        data = sec_read(map_file_sec[8].sec, map_file_sec[8].size, 1);
    else
        data = sec_read(map_file_sec[maindata.scenario].sec, map_file_sec[maindata.scenario].size, 1);
    tim = load_tim(data, 0, 0, 1, 296, 0);
    free(data);
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[436] >> 6) << 37);

    for (i = 0; i < 2; i++) {
        unsigned char *base = m_a_env_on[0] + 16;
        e = (MiniEnv *)m_a_env_on[i];
        *(u128 *)(base + i * 160) = 0;
        e->tag.NREG = 1;
        e->tag.NLOOP = 8;
        e->tag.EOP = 1;
        e->vif[3] = 0x50000009;
        e->vif[1] = 0;
        e->tag.REGS0 = 0xe;
        e->vif[2] = 0;
        e->vif[0] = 0x11000000;
        SetAlphaEnv(e->data, 2, 0x80, 0x80, 1);
        e->data[8] = 1;
        e->data[9] = 0x45;
        e->data[10] = 0x1213030212130302ULL;
        e->data[11] = 0x44;
        e->data[13] = 9;
        e->data[12] = 0;
        e->data[14] = 0x61;
        e->data[15] = 0x15;
    }

    for (i = 0; i < 2; i++) {
        MapBuffer *buf = &map_buff[i];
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
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 255; j++) {
            g->visible = 1;
            g->timer = 0;
            g->info = &group_info[i][j];
            for (k = 0; k < 2; k++) {
                blk = g->packet + k * 0x60;
                MM_SPTEX_HEADER(blk);
                init_spritex(blk + 32, tex0, 1);
                v.v[0] = 168.0f;
                v.v[1] = 240.0f;
                v.v[2] = 184.0f;
                v.v[3] = 256.0f;
                sceVu0FTOI4Vector(&f, &v);
                MM_UV(blk + 32, 0x18, 0x1a, 0x28, 0x2a);
                P64(blk + 32, 0x10) = 0x140808080ULL;
            }
            g++;
        }
    }

    p = map_u_buff[0];
    for (i = 0; i < 2; i++) {
        MM_HEADER(p, 0x500000c1, GT3_TAG[0] + 0x20, (GT3_TAG[1] & ~0xfULL) | 7);
        for (blk = p + 32, j = 0; j < 32; blk += 0x60, j++)
            init_gourtex3(blk, tim, 1);
        p += sizeof(map_u_buff[0]);
    }
    p = map_u_buff4[0];
    for (i = 0; i < 2; i++) {
        MM_HEADER(p, 0x500000e1, GT_TAG[0] + 0x20, (GT_TAG[1] & ~0xfULL) | 7);
        for (blk = p + 32, j = 0; j < 32; blk += 0x70, j++)
            init_gourtex(blk, tim, 1);
        p += sizeof(map_u_buff4[0]);
    }

    player_buff.unit = (MiniUnit *)&unit_group[0xbbe00];
    blk = player_buff.packet;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            MM_FLAT3(blk, j);
            blk += 0x60;
        }
    }

    u = player_buff_child;
    for (i = 0; i < 8; i++) {
        u->unit = (MiniUnit *)&unit_group[i * 0x250 + 0xbc050];
        for (j = 0; j < 2; j++) {
                blk = u->packet + j * 0x60;
            MM_SPTEX_HEADER(blk);
            init_spritex(blk + 32, tex0, 1);
            P64(blk + 32, 0x10) = 0x160004000ULL;
            v.v[0] = 168.0f;
            v.v[1] = 240.0f;
            v.v[2] = 184.0f;
            v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            MM_UV(blk + 32, 0x18, 0x1a, 0x28, 0x2a);
        }
        u++;
    }
    u = unit_buff;
    for (i = 0; i < 324; i++) {
        for (j = 0; j < 2; j++) {
                blk = u->packet + j * 0x60;
            MM_SPTEX_HEADER(blk);
            init_spritex(blk + 32, tex0, 1);
            v.v[0] = 168.0f;
            v.v[1] = 240.0f;
            v.v[2] = 184.0f;
            v.v[3] = 256.0f;
            sceVu0FTOI4Vector(&f, &v);
            MM_UV(blk + 32, 0x18, 0x1a, 0x28, 0x2a);
        }
        u++;
    }
    fb = focus_buff[0][0];
    { int i, j, k, l;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 3; k++) {
                fb->active = 0;
                fb->timer = 0;
                fb->x = fb->z = 0.0f;
                for (l = 0; l < 2; l++) {
                blk = fb->packet + l * 0x60;
                    MM_SPTEX_HEADER(blk);
                    init_spritex(blk + 32, tex0, 1);
                    P64(blk + 32, 0x10) = ((u64)((k << 7) / 3) << 24) | 0x100408040ULL;
                    v.v[0] = 448.0f;
                    v.v[1] = 48.0f;
                    v.v[3] = 112.0f;
                    v.v[2] = 512.0f;
                    sceVu0FTOI4Vector(&f, &v);
                    MM_UV(blk + 32, 0x18, 0x1a, 0x28, 0x2a);
                }
                fb++;
            }
        }
    }
    }
    q = (unsigned char *)&compass[0].gif;
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[432] >> 6) << 37);
    for (i = 0; i < 2; i++) {
        blk = q - 32;
        MM_HEADER(blk, 0x50000008, GT_TAG[0] + 1, (GT_TAG[1] & ~0xfULL) | 7);
        init_gourtex(q, tex0, 1);
        v.v[0] = 480.0f;
        v.v[1] = 176.0f;
        v.v[2] = 512.0f;
        v.v[3] = 208.0f;
        sceVu0FTOI4Vector(&f, &v);
        P16(q, 0x32) = f.h[2];
        P16(q, 0x48) = f.h[0];
        P16(q, 0x60) = f.h[4];
        P16(q, 0x62) = f.h[6];
        P16(q, 0x18) = f.h[0];
        P16(q, 0x1a) = f.h[2];
        P16(q, 0x30) = f.h[4];
        P16(q, 0x4a) = f.h[6];
        q += sizeof(compass[0]);
    }
}
