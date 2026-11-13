#include "044_kanji.h"

void KPutsSPControlLoop(int id)
{
    SpAnim *p = &kc.sp_anim[id][0];
    SpVertex *v;
    int x, y, w, h;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        w = p->from_y - p->from_x;
        h = p->to_y - p->to_x;
        if (p->from_y >= p->counter && p->counter + 640 >= p->from_x) {
            x = gScreenX + p->from_x - p->counter;
            y = gScreenY + p->to_x;
        } else if (p->time < p->counter + 640 && p->from_x < 640) {
            x = gScreenX + p->from_x + (p->time - p->counter);
            y = gScreenY + p->to_x;
        } else {
            x = gScreenX + 640;
            y = gScreenY + p->to_x;
        }
        v[1].w1.pos.pad = 0xffff;
        v[2].w1.pos.pad = 0xffff;
        v[3].w1.pos.pad = 0xffff;
        v[4].w1.pos.pad = 0xffff;
        v[1].w1.pos.x = x * 16;
        v[3].w1.pos.x = x * 16;
        v[1].w1.pos.y = y * 16;
        v[2].w1.pos.x = (x + w) * 16;
        v[3].w1.pos.y = (y + h) * 16;
        v[4].w1.pos.x = (x + w) * 16;
        v[4].w1.pos.y = (y + h) * 16;
        v[2].w1.pos.y = y * 16;
        p->counter = (p->counter + p->step) % (p->time > 0 ? p->time : 1);
    }
}
