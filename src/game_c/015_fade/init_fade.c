#include "015_fade.h"

void init_fade(void)
{
    int i;
    FadePacket *p;
    FadeTile *t;

    for (i = 0; i < 2; i++) {
        p = &fade_buff[i];
        t = &fade_buff[i].tile;
        *(u128 *)&fade_buff[i].tag = 0;
        p->dma[0] = 0x11000000;
        p->tag.loops = 5;
        fade_buff[i].tag.eop = 1;
        p->tag.nreg = 1;
        p->tag.reg = 14;
        p->dma[3] = 0x5000000a;
        p->prim = 0x5000e;
        p->primReg = 0x48;
        p->dma[1] = 0;
        p->dma[2] = 0;
        SetAlphaEnv(fade_buff[i].alpha, 2, 128, 64, 1);
        init_tile_tag(t, 1);
        t->x0 = 0x6c00;
        t->y0 = 0x7940;
        t->x1 = 0x9400;
        t->y1 = 0x86c0;
        t->z0 = 65535;
        t->z1 = 65535;
    }
    for (i = 0; i < 2; i++) {
        fade_buff_NoPri[i] = fade_buff[i];
        fade_buff_NoPri[i].prim = 0x51001;
    }
    fade_data[0] = 0;
    fade_data[1] = 1;
    fade_data[2] = 0;
}
