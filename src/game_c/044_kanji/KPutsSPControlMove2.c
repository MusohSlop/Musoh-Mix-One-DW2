#include "044_kanji.h"

void KPutsSPControlMove2(int id)
{
    SpAnim *p = &kc.sp_anim[id][0];
    SpVertex *v;
    int t, dy;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        if (p->counter == p->time)
            p->active = 0;
        else {
            if (p->counter % (p->from_y > 0 ? p->from_y : 1) == 0) {
                dy = p->to_x;
                t = v[1].w1.pos.x >> 4;
                v[1].w1.pos.x = (p->from_x + t) << 4;
                t = v[2].w1.pos.x >> 4;
                v[2].w1.pos.x = (p->from_x + t) << 4;
                t = v[3].w1.pos.x >> 4;
                v[3].w1.pos.x = (p->from_x + t) << 4;
                t = v[4].w1.pos.x >> 4;
                v[4].w1.pos.x = (p->from_x + t) << 4;
                t = v[1].w1.pos.y >> 4;
                v[1].w1.pos.y = (t + dy / gResV_div) << 4;
                t = v[2].w1.pos.y >> 4;
                v[2].w1.pos.y = (t + dy / gResV_div) << 4;
                t = v[3].w1.pos.y >> 4;
                v[3].w1.pos.y = (t + dy / gResV_div) << 4;
                t = v[4].w1.pos.y >> 4;
                v[4].w1.pos.y = (t + dy / gResV_div) << 4;
            }
        }
        p->counter++;
    }
}
