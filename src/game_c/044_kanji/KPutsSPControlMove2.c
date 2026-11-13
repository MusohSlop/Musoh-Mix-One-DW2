#include "044_kanji.h"

void KPutsSPControlMove2(int id)
{
    SpAnim *p = &kc.sp_anim[id][0];
    SpVertex *v;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        if (p->counter == p->time)
            p->active = 0;
        else {
            if (p->counter % (p->from_y > 0 ? p->from_y : 1) == 0) {
                v[1].w1.pos.x = (p->from_x + (v[1].w1.pos.x >> 4)) * 16;
                v[2].w1.pos.x = (p->from_x + (v[2].w1.pos.x >> 4)) * 16;
                v[3].w1.pos.x = (p->from_x + (v[3].w1.pos.x >> 4)) * 16;
                v[4].w1.pos.x = (p->from_x + (v[4].w1.pos.x >> 4)) * 16;
                v[1].w1.pos.y = ((v[1].w1.pos.y >> 4) + p->to_x / gResV_div) * 16;
                v[2].w1.pos.y = ((v[2].w1.pos.y >> 4) + p->to_x / gResV_div) * 16;
                v[3].w1.pos.y = ((v[3].w1.pos.y >> 4) + p->to_x / gResV_div) * 16;
                v[4].w1.pos.y = ((v[4].w1.pos.y >> 4) + p->to_x / gResV_div) * 16;
            }
        }
        p->counter++;
    }
}
