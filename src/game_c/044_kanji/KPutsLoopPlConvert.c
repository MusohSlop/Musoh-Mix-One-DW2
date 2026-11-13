#include "044_kanji.h"

void KPutsLoopPlConvert(int id, unsigned int time)
{
    int left;
    int top, bottom, x, total, rest;
    unsigned int i;

    if (kc.loop_id == 0x100) {
        left = (KspbufSelect(1, kc.entry[id].start)->vertex[1].w1.pos.x >> 4) - gScreenX;
    } else {
        SpAnim *a = &kc.sp_anim[kc.entry[kc.loop_id].start][0];

        left = a->time - a->counter;
    }
    bottom = 0;
    top = 0;
    x = 0;
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        SpVertex *v = KspbufSelect(1, i)->vertex;
        int x0 = (v[1].w1.pos.x >> 4) - gScreenX;
        int y0 = (v[1].w1.pos.y >> 4) - gScreenY;
        int x1 = (v[4].w1.pos.x >> 4) - gScreenX;
        int y1 = (v[4].w1.pos.y >> 4) - gScreenY;
        int w = x1 - x0;
        SpAnim *p = &kc.sp_anim[i][0];

        if (top == 0) {
            top = y0;
            bottom = y1;
        }
        p->active = 1;
        p->mode = 6;
        p->from_x = x;
        p->to_x = top;
        p->from_y = x + w;
        p->to_y = bottom;
        p->pad18 = 0;
        p->step = 0;
        p->time = time;
        p->counter = 0;
        x = x + w + 1;
    }
    total = x + 640;
    rest = total - (total < left ? total : left);
    for (i = kc.entry[id].start; i <= kc.entry[id].end; i++) {
        SpAnim *p = &kc.sp_anim[i][0];

        p->pad18 = total;
        p->step = time ? 640 / time : 640;
        p->time = total;
        p->counter = rest;
    }
}
