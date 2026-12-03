#include "069_setprim.h"

void GSPRM_InitGourTexPacket(GsprmGourTexPacket *p, u_long64 tex0, GsprmTexInfo *t, int z, int (*col)[4])
{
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
    p->env.ptag[0] = GT_TAG[0] + 1;
    p->env.ptag[1] = (GT_TAG[1] & ~0xfULL) | 7;
#endif
    init_gourtex(&p->tex0, tex0, 1);
    p->v[0].xyz.x = (gScreenX + t->x) << 4;
    p->v[0].xyz.y = (gScreenY + t->y / gResV_div) << 4;
    p->v[0].xyz.z = z;
    p->v[1].xyz.x = (gScreenX + (t->x + t->w)) << 4;
    p->v[1].xyz.y = (gScreenY + t->y / gResV_div) << 4;
    p->v[1].xyz.z = z;
    p->v[2].xyz.x = (gScreenX + t->x) << 4;
    p->v[2].xyz.y = (gScreenY + (t->y + t->h) / gResV_div) << 4;
    p->v[2].xyz.z = z;
    p->v[3].xyz.x = (gScreenX + (t->x + t->w)) << 4;
    p->v[3].xyz.y = (gScreenY + (t->y + t->h) / gResV_div) << 4;
    p->v[3].xyz.z = z;
    p->v[0].uv.u = t->u << 4;
    p->v[0].uv.v = t->v << 4;
    p->v[1].uv.u = (t->u + t->w) << 4;
    p->v[1].uv.v = t->v << 4;
    p->v[2].uv.u = t->u << 4;
    p->v[2].uv.v = (t->v + t->h) << 4;
    p->v[3].uv.u = (t->u + t->w) << 4;
    p->v[3].uv.v = (t->v + t->h) << 4;
    p->env.clamp.data = GSPRM_CLAMP(2, 2, t->u, t->u + t->w - 1, t->v, t->v + t->h - 1);
    p->v[0].rgbaq = GSPRM_RGBAQ(col[0][0], col[0][1], col[0][2], col[0][3], 1);
    p->v[1].rgbaq = GSPRM_RGBAQ(col[1][0], col[1][1], col[1][2], col[1][3], 1);
    p->v[2].rgbaq = GSPRM_RGBAQ(col[2][0], col[2][1], col[2][2], col[2][3], 1);
    p->v[3].rgbaq = GSPRM_RGBAQ(col[3][0], col[3][1], col[3][2], col[3][3], 1);
}
