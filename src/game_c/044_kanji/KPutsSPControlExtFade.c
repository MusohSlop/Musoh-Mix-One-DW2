#include "044_kanji.h"

#define ALPHA_MASK 0xffffffff00ffffffULL

void KPutsSPControlExtFade(int id)
{
    SpAnim *p = &kc.sp_anim[id][1];
    SpVertex *v;
    int from, to, a, done;
    unsigned int half;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        if (p->counter <= p->time) {
            SP_PRIM(&v[0]) = 0x35c;
            if (p->mode == 12) {
                from = 128;
                to = 0;
            } else {
                from = 0;
                to = 128;
            }
            half = p->time / 2;
            if (p->counter < half) {
                a = Kajyuu(from, half - p->counter, to, p->counter);
                v[0].color = (v[0].color & ALPHA_MASK) | a << 24;
                v[1].color = (v[1].color & ALPHA_MASK) | a << 24;
                v[2].color = (v[2].color & ALPHA_MASK) | from << 24;
                v[3].color = (v[3].color & ALPHA_MASK) | from << 24;
            } else {
                done = p->counter - half;
                a = Kajyuu(from, half - done, to, done);
                v[0].color = (v[0].color & ALPHA_MASK) | to << 24;
                v[1].color = (v[1].color & ALPHA_MASK) | to << 24;
                v[2].color = (v[2].color & ALPHA_MASK) | a << 24;
                v[3].color = (v[3].color & ALPHA_MASK) | a << 24;
            }
            p->counter++;
        } else {
            if (p->mode == 11)
                SP_PRIM(&v[0]) = 0x31c;
            p->active = 0;
        }
    }
}
