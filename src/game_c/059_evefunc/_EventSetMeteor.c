#include "ee_macros.h"
#include "059_evefunc.h"

void _EventSetMeteor(short *pos, float *offset)
{
    MeteorData *p;
    int i;

    _sMotEveData.meteor_active = 1;
    _sMeteorMger.start[0] = pos[0] + offset[0];
    _sMeteorMger.start[1] = -(float)pos[1] + offset[1];
    _sMeteorMger.start[2] = -(float)pos[2] + offset[2];
    _sMeteorMger.start[3] = 1.0f;
    _sMeteorMger.end[0] = pos[3] + offset[0];
    _sMeteorMger.end[1] = -(float)pos[4] + offset[1];
    _sMeteorMger.end[2] = -(float)pos[5] + offset[2];
    _sMeteorMger.end[3] = 1.0f;
    ee_vsub_xyzw(_sMeteorMger.dir, _sMeteorMger.end, _sMeteorMger.start);
    sceVu0Normalize(_sMeteorMger.dir, _sMeteorMger.dir);
    _sMeteorMger.flag = 0;
    _sMeteorMger.count = 0;
    _sMeteorMger.phase = 0;
    _sMeteorMger.speed = 60.0f;
    for (i = 0; i < 2; i++) {
        p = &_sMeteorData[i];
        *(u128 *)&_sMeteorData[i].giftag = 0;
        p->dma[3] = 0x5000000c;
        p->dma[2] = 0x11000000;
        p->giftag.nloop = 3;
        p->giftag.eop = 1;
        p->giftag.nreg = 1;
        p->giftag.reg0 = 14;
        p->ad[0] = 0x8000008000ULL;
        p->ad[1] = 59;
        p->ad[2] = 0x3000f;
        p->ad[3] = 72;
        p->ad[4] = 0x4000000068ULL;
        p->ad[5] = 67;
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
        p->tile.vertex[0].a = 860;
    }
}
