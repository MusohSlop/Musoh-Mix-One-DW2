#include "015_fade.h"

enum {
    VIF_FLUSH = 0x11000000,
    VIF_DIRECT = 0x50000000,
    FADE_GIF_QWORDS = sizeof(FadePacket) / 16 - 1,
    FADE_ENV_WRITES = 5,
    GIF_REG_AD = 14
};

enum {
    GS_REG_TEST_2 = 0x48,
    GS_TEST_DEPTH_GEQUAL = (1 << 16) | (2 << 17),
    GS_TEST_ATST_NE = 7 << 1,
    GS_TEST_ALPHA_FB_ONLY = (1 << 12) | 1  /* Alpha test NEVER, write framebuffer on failure. */
};

void init_fade(void)
{
    int i;
    FadePacket *p;
    FadeTile *t;

    for (i = 0; i < 2; i++) {
        p = &fade_buff[i];
        t = &fade_buff[i].tile;
        *(u128 *)&fade_buff[i].tag = 0;
        p->tag.loops = FADE_ENV_WRITES;
        fade_buff[i].tag.eop = 1;
        p->tag.nreg = 1;
        p->dma[3] = VIF_DIRECT | FADE_GIF_QWORDS;
        p->tag.reg = GIF_REG_AD;
        p->prim = GS_TEST_DEPTH_GEQUAL | GS_TEST_ATST_NE;
        p->dma[1] = 0;
        p->primReg = GS_REG_TEST_2;
        p->dma[2] = 0;
        p->dma[0] = VIF_FLUSH;
        SetAlphaEnv(fade_buff[i].alpha, 2, 128, 64, 1);
        init_tile_tag(t, 1);
        t->x0 = 0x6c00;
        t->y0 = 0x7940;
        t->z1 = 65535;
        t->z0 = 65535;
        t->x1 = 0x9400;
        t->y1 = 0x86c0;
    }
    {
        FadePacket *destination = fade_buff_NoPri;
        for (i = 0; i < 2; i++, destination++) {
            *destination = fade_buff[i];
            destination->prim = GS_TEST_DEPTH_GEQUAL | GS_TEST_ALPHA_FB_ONLY;
        }
    }
    fade_data[0] = 0;
    fade_data[1] = 1;
    fade_data[2] = 0;
}
