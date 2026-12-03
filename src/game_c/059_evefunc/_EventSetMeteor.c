#include "ee_macros.h"
#include "059_evefunc.h"

enum {
    VIF_FLUSH = 0x11000000,
    VIF_DIRECT = 0x50000000,
    METEOR_GIF_QWORDS = sizeof(MeteorData) / sizeof(u128) - 1,
    GIF_REG_AD = 14,
    GS_TEXA = 0x3b,
    GS_TEST_2 = 0x48,
    GS_ALPHA_2 = 0x43,
    GS_TEST_ALPHA_NONZERO = (7 << 1) | 1,
    GS_TEST_DEPTH_ALWAYS = (1 << 16) | (1 << 17),
    GS_UV_TEXEL = 16,
    METEOR_U_LAST = 63 * GS_UV_TEXEL,
    METEOR_V_FIRST = 192 * GS_UV_TEXEL,
    METEOR_V_LAST = 255 * GS_UV_TEXEL,
    METEOR_PRIMITIVE = 0x35c  /* Textured, blended Gouraud strip in context 2. */
};

void _EventSetMeteor(short endpoints[6], float translation[4])
{
    MeteorData *base;
    MeteorData *p;
    GourTex *t;
    int i;
    int off;
    MeteorData *q;

    _sMotEveData.meteor_active = 1;
    /* The command holds two signed XYZ triples relative to the event origin. */
    _sMeteorMger.start[0] = endpoints[0] + translation[0];
    _sMeteorMger.start[1] = -(float)endpoints[1] + translation[1];
    _sMeteorMger.start[2] = -(float)endpoints[2] + translation[2];
    _sMeteorMger.start[3] = 1.0f;
    _sMeteorMger.end[0] = endpoints[3] + translation[0];
    _sMeteorMger.end[1] = -(float)endpoints[4] + translation[1];
    _sMeteorMger.end[2] = -(float)endpoints[5] + translation[2];
    _sMeteorMger.end[3] = 1.0f;
    ee_vsub_xyzw(_sMeteorMger.dir, _sMeteorMger.end, _sMeteorMger.start);
    sceVu0Normalize(_sMeteorMger.dir, _sMeteorMger.dir);
    _sMeteorMger.angle = 0;
    _sMeteorMger.size = 0;
    _sMeteorMger.count = 0;
    _sMeteorMger.speed = 60.0f;
    base = _sMeteorData;
    for (i = 0, off = 0; i < 2; i++, off += sizeof(MeteorData)) {
        p = &_sMeteorData[i];
        q = (MeteorData *)((char *)base + off);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no VIF quadword or GIF tag (the meteor's recorder reads the A+D pairs and the tile) */
        (void)q;
#else
        *(u128 *)&q->giftag = (u128){0};
        p->dma[2] = VIF_FLUSH;
        p->dma[3] = VIF_DIRECT | METEOR_GIF_QWORDS;
        p->giftag.nloop = sizeof(p->ad) / sizeof(u128);
        p->giftag.eop = 1;
        p->dma[0] = 0;
        p->giftag.nreg = 1;
        p->dma[1] = 0;
        p->giftag.reg0 = GIF_REG_AD;
#endif
        p->ad[0] = 0x8000008000ULL;
        p->ad[1] = GS_TEXA;
        t = &_sMeteorData[i].tile;
        p->ad[2] = GS_TEST_ALPHA_NONZERO | GS_TEST_DEPTH_ALWAYS;
        p->ad[3] = GS_TEST_2;
        p->ad[4] = 0x4000000068ULL;
        p->ad[5] = GS_ALPHA_2;
        init_gourtex_tag(t, STAR01_TEX, 1);
        t->vertex[0].u = 0;
        t->vertex[0].v = METEOR_V_FIRST;
        t->vertex[1].u = METEOR_U_LAST;
        t->vertex[1].v = METEOR_V_FIRST;
        t->vertex[2].u = 0;
        p->tile.head[3] = METEOR_PRIMITIVE;
        t->vertex[2].v = METEOR_V_LAST;
        t->vertex[3].u = METEOR_U_LAST;
        t->vertex[3].v = METEOR_V_LAST;
    }
}
