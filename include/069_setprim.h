#ifndef DW2_069_SETPRIM_H
#define DW2_069_SETPRIM_H
/* setprim.c: GS packet builders (GIF tag + A+D environment block + one primitive). */
typedef unsigned long long u_long64;

/* One A+D register write (data, register address). */
typedef struct GsprmAD {
    u_long64 data;
    u_long64 addr;
} GsprmAD;

/* 0x90-byte environment block shared by every packet of this file. */
typedef struct GsprmEnv {
    u_long64 tag[2];            /* 0x00 GIF tag, A+D */
    GsprmAD tex1;               /* 0x10 TEX1_2 */
    GsprmAD clamp;              /* 0x20 CLAMP_2 */
    GsprmAD alpha;              /* 0x30 ALPHA_2 */
    GsprmAD pabe;               /* 0x40 PABE */
    GsprmAD texa;               /* 0x50 TEXA */
    GsprmAD test;               /* 0x60 TEST_2 */
    GsprmAD dthe;               /* 0x70 DTHE */
    u_long64 ptag[2];           /* 0x80 primitive GIF tag */
} GsprmEnv;

typedef struct GsprmXYZ {
    short x, y;
    int z;
} GsprmXYZ;

typedef struct GsprmUV {
    short u, v;
    int pad;
} GsprmUV;

typedef struct GsprmTilePacket {
    GsprmEnv env;
    u_long64 prim;              /* 0x90 */
    u_long64 rgbaq;             /* 0x98 */
    GsprmXYZ xyz[2];            /* 0xa0 */
} GsprmTilePacket;

typedef struct GsprmSprtPacket {
    GsprmEnv env;
    u_long64 tex0;              /* 0x90 */
    u_long64 prim;              /* 0x98 */
    u_long64 rgbaq;             /* 0xa0 */
    GsprmUV uv0;                /* 0xa8 */
    GsprmXYZ xyz0;              /* 0xb0 */
    GsprmUV uv1;                /* 0xb8 */
    GsprmXYZ xyz1;              /* 0xc0 */
} GsprmSprtPacket;

typedef struct GsprmGourVtx {
    u_long64 rgbaq;
    GsprmXYZ xyz;
} GsprmGourVtx;

typedef struct GsprmGourPacket {
    GsprmEnv env;
    u_long64 prim;              /* 0x90 */
    GsprmGourVtx v[4];          /* 0x98 */
} GsprmGourPacket;

typedef struct GsprmGourTexVtx {
    u_long64 rgbaq;
    GsprmUV uv;
    GsprmXYZ xyz;
} GsprmGourTexVtx;

typedef struct GsprmGourTexPacket {
    GsprmEnv env;
    u_long64 tex0;              /* 0x90 */
    u_long64 prim;              /* 0x98 */
    GsprmGourTexVtx v[4];       /* 0xa0 */
} GsprmGourTexPacket;

/* Texture rectangle: screen position, texel origin, size, filter. */
typedef struct GsprmTexInfo {
    int x, y;                   /* 0x00 */
    int u, v;                   /* 0x08 */
    int w, h;                   /* 0x10 */
    int clut;                   /* 0x18 */
    int filter;                 /* 0x1c */
} GsprmTexInfo;

extern u_long64 TL_TAG[2], SPTEX_TAG[2], GR_TAG[2], GT_TAG[2];
extern void init_tile(u_long64 *, int);
extern void init_spritex(u_long64 *, u_long64, int);
extern void init_gour(u_long64 *, int);
extern void init_gourtex(u_long64 *, u_long64, int);

extern volatile int gScreenX, gScreenY, gResV_div;  /* volatile per route B (docs/PROCESS.md) */

#define GSPRM_RGBAQ(r, g, b, a, q) \
    ((u_long64)(r) | ((u_long64)(g) << 8) | ((u_long64)(b) << 16) | ((u_long64)(a) << 24) | \
     ((u_long64)(q) << 32))
#define GSPRM_TEX1(lcm, mmag, mmin) \
    ((u_long64)(lcm) | ((u_long64)(mmag) << 5) | ((u_long64)(mmin) << 6))
#define GSPRM_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long64)(wms) | ((u_long64)(wmt) << 2) | ((u_long64)(minu) << 4) | ((u_long64)(maxu) << 14) | \
     ((u_long64)(minv) << 24) | ((u_long64)(maxv) << 34))

#include "dw2_setprim_rec.h"   /* (PC: these packets as the renderer's draws) */

#endif
