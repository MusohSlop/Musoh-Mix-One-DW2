#include "069_setprim.h"

void GSPRM_InitTilePacket(GsprmTilePacket *p, int *xy, int z, int *wh, int *col)
{
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* (PC: the GIF tags are not read: the recorders say the words, include/dw2_setprim_rec.h) */
    p->env.tag[0] = 0x1000000000000007ULL;
    p->env.tag[1] = 0xe;
#endif
    p->env.tex1.data = 1;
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
    p->env.ptag[0] = TL_TAG[0] + 1;
    p->env.ptag[1] = TL_TAG[1];
#endif
    init_tile(&p->prim, 1);
    p->xyz[0].x = (gScreenX + xy[0]) << 4;
    p->xyz[0].y = (gScreenY + xy[1] / gResV_div) << 4;
    p->xyz[0].z = z;
    p->xyz[1].x = (gScreenX + (xy[0] + wh[0])) << 4;
    p->xyz[1].y = (gScreenY + (xy[1] + wh[1]) / gResV_div) << 4;
    p->xyz[1].z = z;
    p->rgbaq = GSPRM_RGBAQ(col[0], col[1], col[2], col[3], 1);
}
