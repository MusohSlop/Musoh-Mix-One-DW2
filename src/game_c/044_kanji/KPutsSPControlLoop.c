#include "platform.h"
#include "044_kanji.h"

#if DW2_PLATFORM == DW2_PLATFORM_PC
/* (PC, wide picture: see KPutsLoopPlConvert) the line's way is the picture's whole width */
extern int dw2_pc_loop_wide;
extern void dw2_gpu_wide_mark(const void *at, unsigned int size, int side);
#define LOOP_SPAN (640 + 2 * dw2_pc_loop_wide)
#define LOOP_LEFT (-dw2_pc_loop_wide)
#else
#define LOOP_SPAN 640
#define LOOP_LEFT 0
#endif

void KPutsSPControlLoop(int id)
{
    SpAnim *p = &kc.sp_anim[id][0];
    SpVertex *v;
    int x, y, w, h;

    if (kc.sp_enabled && p->active) {
        v = KspbufSelect(1, id)->vertex;
        w = p->from_y - p->from_x;
        h = p->to_y - p->to_x;
        if (p->from_y >= p->counter && p->counter + LOOP_SPAN >= p->from_x) {
            x = gScreenX + LOOP_LEFT + p->from_x - p->counter;
            y = gScreenY + p->to_x;
        } else if (p->time < p->counter + LOOP_SPAN && p->from_x < LOOP_SPAN) {
            x = gScreenX + LOOP_LEFT + p->from_x + (p->time - p->counter);
            y = gScreenY + p->to_x;
        } else {
            x = gScreenX + LOOP_LEFT + LOOP_SPAN;
            y = gScreenY + p->to_x;
        }
#if DW2_PLATFORM == DW2_PLATFORM_PC
        if (dw2_pc_loop_wide) {
            dw2_gpu_wide_mark(KspbufSelect(1, id), 144, 2);
            dw2_gpu_wide_mark(KspbufSelect(2, id), 144, 2);
        }
#endif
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
