#include "ee_macros.h"
#include "059_evefunc.h"

enum {
    GS_TEXA = 0x3b,
    GS_TEST_1 = 0x48,
    GS_ALPHA_2 = 0x43
};

void _EventSetMeteor(short endpoints[6], float translation[4])
{
    MeteorData *p;
    int i;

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
    for (i = 0; i < 2; i++) {
        p = &_sMeteorData[i];
        *(u128 *)&_sMeteorData[i].giftag = 0;
        p->dma[3] = 0x5000000c;
        p->dma[2] = 0x11000000;
        p->giftag.eop = 1;
        p->giftag.nloop = 3;
        p->giftag.nreg = 1;
        p->giftag.reg0 = 14;
        p->ad[0] = 0x8000008000ULL;
        p->ad[1] = GS_TEXA;
        p->ad[2] = 0x3000f;
        p->ad[3] = GS_TEST_1;
        p->ad[4] = 0x4000000068ULL;
        p->ad[5] = GS_ALPHA_2;
        p->dma[0] = 0;
        p->dma[1] = 0;
        init_gourtex_tag(&p->tile, STAR01_TEX, 1);
        p->tile.vertex[0].u = 0;
        p->tile.vertex[0].v = 3072;
        p->tile.vertex[1].u = 1008;
        p->tile.vertex[1].v = 3072;
        p->tile.vertex[2].u = 0;
        p->tile.vertex[2].v = 4080;
        p->tile.vertex[3].u = 1008;
        p->tile.vertex[3].v = 4080;
        p->tile.head[3] = 860;
    }
}
