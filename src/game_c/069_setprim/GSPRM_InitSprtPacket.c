#include "069_setprim.h"

void GSPRM_InitSprtPacket(GsprmSprtPacket *p, u_long64 tex0, GsprmTexInfo *t, int z)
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
    p->env.ptag[0] = SPTEX_TAG[0] + 1;
    p->env.ptag[1] = (SPTEX_TAG[1] & ~0xfULL) | 7;
#endif
    init_spritex(&p->tex0, tex0, 1);
    p->xyz0.x = (gScreenX + t->x) << 4;
    p->xyz0.y = (gScreenY + t->y / gResV_div) << 4;
    p->xyz0.z = z;
    p->xyz1.x = (gScreenX + (t->x + t->w)) << 4;
    p->xyz1.y = (gScreenY + (t->y + t->h) / gResV_div) << 4;
    p->xyz1.z = z;
    p->uv0.u = t->u << 4;
    p->uv0.v = t->v << 4;
    p->uv1.u = (t->u + t->w) << 4;
    p->uv1.v = (t->v + t->h) << 4;
    p->env.clamp.data = GSPRM_CLAMP(2, 2, t->u, t->u + t->w - 1, t->v, t->v + t->h - 1);
}
