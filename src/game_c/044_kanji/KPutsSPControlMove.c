#include "044_kanji.h"

void KPutsSPControlMove(int id)
{
    SpAnim *p = &kc.sp_anim[id][0];
    SpVertex *v;
    int x, y, rest;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        if (p->counter == p->time) {
            p->active = 0;
            v[1].w1.pos.x = p->to_x * 16;
            v[2].w1.pos.x = p->to_y * 16;
            v[3].w1.pos.x = p->to_x * 16;
            v[4].w1.pos.x = p->to_y * 16;
        } else {
            rest = p->time - p->counter;
            if (rest < 4) {
                x = (rest & 1) ? p->to_x - 2 : p->to_x + 2;
                y = (rest & 1) ? p->to_y - 2 : p->to_y + 2;
            } else {
                int done = p->counter + 4;

                x = Kajyuu(p->from_x, p->time - done, p->to_x, p->counter);
                y = Kajyuu(p->from_y, p->time - (p->counter + 4), p->to_y, p->counter);
            }
            v[4].w1.pos.x = y * 16;
            v[3].w1.pos.x = x * 16;
            v[1].w1.pos.x = x * 16;
            v[2].w1.pos.x = y * 16;
        }
        p->counter++;
    }
}
