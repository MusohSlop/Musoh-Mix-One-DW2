#include "044_kanji.h"

#define ALPHA_MASK 0xffffffff00ffffffULL

void KPutsSPControlLeftFade(int id)
{
    SpAnim *p = &kc.sp_anim[id][1];
    SpVertex *v;
    int time, counter, half, rest, a, b, n;
    u64 c0, c1, c2, c3;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        if (p->counter <= p->time) {
            SP_PRIM(&v[0]) = 0x35c;
            time = p->time;
            counter = p->counter;
            half = time / 2;
            rest = counter - half;
            if (half >= counter)
                rest = 0;
            half = time - half;
            a = Kajyuu(0, time - counter, 128, counter);
            b = Kajyuu(0, half - rest, 128, rest);
            c0 = (v[0].color & ALPHA_MASK) | a << 24;
            c1 = (v[1].color & ALPHA_MASK) | b << 24;
            c2 = (v[2].color & ALPHA_MASK) | a << 24;
            c3 = (v[3].color & ALPHA_MASK) | b << 24;
            v[0].color = c0;
            v[1].color = c1;
            v[2].color = c2;
            v[3].color = c3;
            n = p->time / 2;
            rest = p->counter;
            if (n >= rest) {
                half = n - rest;
                a = Kajyuu(p->from_x, half, p->to_x, rest) * 16;
                v[2].uv.u = a;
                v[4].uv.u = a;
                a = Kajyuu(p->from_y, half, p->to_y, rest) * 16;
                v[2].w1.pos.x = a;
                v[4].w1.pos.x = a;
            }
            p->counter++;
        } else {
            SP_PRIM(&v[0]) = 0x31c;
            v[0].color = (v[0].color & ALPHA_MASK) | 128 << 24;
            v[1].color = (v[1].color & ALPHA_MASK) | 128 << 24;
            v[2].color = (v[2].color & ALPHA_MASK) | 128 << 24;
            v[3].color = (v[3].color & ALPHA_MASK) | 128 << 24;
            p->active = 0;
        }
    }
}
