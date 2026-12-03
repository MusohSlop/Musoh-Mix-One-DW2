/* US-only (SLUS_200.79 0x2c1c48): the Japanese build has no GSPRM_InitGourTexPacket_EXT. */
#include "region.h"
/* Quads in the strip: 21 in France, 22 in Germany (longer text), 15 elsewhere. */
#if DW2_REGION == DW2_REGION_FR
#define GT_N 21
#elif DW2_REGION == DW2_REGION_DE
#define GT_N 22
#else
#define GT_N 15
#endif

#if DW2_REGION >= DW2_REGION_US
#include "069_setprim.h"

/* One textured Gouraud quad of the strip: the tail of GsprmGourTexPacket (0x70 bytes). */
typedef struct GsprmGourTexQuad {
    u_long64 tex0;              /* 0x00 */
    u_long64 prim;              /* 0x08 */
    GsprmGourTexVtx v[4];       /* 0x10 */
} GsprmGourTexQuad;

typedef struct GsprmGourTexStrip {
    GsprmEnv env;
    GsprmGourTexQuad q[GT_N];     /* 0x90 */
} GsprmGourTexStrip;

void GSPRM_InitGourTexPacket_EXT(GsprmGourTexStrip *p, u_long64 tex0, GsprmTexInfo *t, int z, int (*col)[4])
{
    int i;

#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* (PC: the GIF tags are not read: the recorders say the words, include/dw2_setprim_rec.h) */
    p->env.tag[0] = 0x1000000000000007ULL;
    p->env.tag[1] = 0xe;
#endif
    p->env.tex1.data = GSPRM_TEX1(1, t->filter, t->filter);
    p->env.tex1.addr = 0x15;
    p->env.clamp.data = 0;
    p->env.clamp.addr = 9;
    p->env.alpha.data = 0x8000000000ULL;
    p->env.alpha.addr = 0x43;
    p->env.pabe.data = 0;
    p->env.pabe.addr = 0x49;
    p->env.texa.data = 0x8000000000ULL;
    p->env.texa.addr = 0x3b;
    p->env.test.data = 0x5000f;
    p->env.test.addr = 0x48;
    p->env.dthe.data = 0;
    p->env.dthe.addr = 0x45;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)
    p->env.ptag[0] = GT_TAG[0] + GT_N;
    p->env.ptag[1] = (GT_TAG[1] & ~0xfULL) | 7;
#endif
    for (i = 0; i < GT_N; i++) {
        GsprmGourTexQuad *q;

        init_gourtex(&p->q[i].tex0, tex0, 1);
        /* integer sum: the original rebuilds the quad pointer as (i*112 + p) + 0x90 after the call */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        q = (GsprmGourTexQuad *)(i * 112 + (__INTPTR_TYPE__)p + 144);
#else
        q = (GsprmGourTexQuad *)(i * 112 + (int)p + 144);
#endif
        q->v[0].xyz.x = (gScreenX + t->x) << 4;
        q->v[0].xyz.y = (gScreenY + t->y / gResV_div) << 4;
        q->v[0].xyz.z = z;
        q->v[1].xyz.x = (gScreenX + (t->x + t->w)) << 4;
        q->v[1].xyz.y = (gScreenY + t->y / gResV_div) << 4;
        q->v[1].xyz.z = z;
        q->v[2].xyz.x = (gScreenX + t->x) << 4;
        q->v[2].xyz.y = (gScreenY + (t->y + t->h) / gResV_div) << 4;
        q->v[2].xyz.z = z;
        q->v[3].xyz.x = (gScreenX + (t->x + t->w)) << 4;
        q->v[3].xyz.y = (gScreenY + (t->y + t->h) / gResV_div) << 4;
        q->v[3].xyz.z = z;
        q->v[0].uv.u = t->u << 4;
        q->v[0].uv.v = t->v << 4;
        q->v[1].uv.u = (t->u + t->w) << 4;
        q->v[1].uv.v = t->v << 4;
        q->v[2].uv.u = t->u << 4;
        q->v[2].uv.v = (t->v + t->h) << 4;
        q->v[3].uv.u = (t->u + t->w) << 4;
        q->v[3].uv.v = (t->v + t->h) << 4;
        q->v[0].rgbaq = GSPRM_RGBAQ(col[0][0], col[0][1], col[0][2], col[0][3], 1);
        q->v[1].rgbaq = GSPRM_RGBAQ(col[1][0], col[1][1], col[1][2], col[1][3], 1);
        q->v[2].rgbaq = GSPRM_RGBAQ(col[2][0], col[2][1], col[2][2], col[2][3], 1);
        q->v[3].rgbaq = GSPRM_RGBAQ(col[3][0], col[3][1], col[3][2], col[3][3], 1);
    }
}
#endif
