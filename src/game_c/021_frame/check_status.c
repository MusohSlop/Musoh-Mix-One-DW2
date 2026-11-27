/* frame.c: check_status. Musou gauge, guard/charge counters and the run speed of motion 77. */
#include "021_frame.h"
#include "region.h"
/* Europe runs at 50 Hz: per-frame speeds, steps and the motion thresholds tied to them are the US value
   times 1.2 (folded in single precision: 14.0f * 1.2f is 16.8f's 0x41866667). */
#ifndef PAL_SCALE
#if DW2_REGION >= DW2_REGION_EU
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define PAL_SCALE(x) (x)
#endif
#endif

#define HP(u) (*(short *)&(u)->bytes[12])
#define LIFE(u) (*(short *)&(u)->bytes[18])
#define LIFE_MAX(u) (*(short *)&(u)->bytes[16])

extern void IncreaseSpecialPower(FrameUnit *unit, int);
extern void RenewItemResult(FrameUnit *unit);

void check_status(FrameUnit *u)
{
    Frame *f = &u->frame;

    if (f->input.half[0] & 0x10)
        LIFE(u) = LIFE_MAX(u);
    else if (f->motion == 76
             || (f->motion >= 128 && (f->animation->flags & 8)
                 && (float)f->animation->start_frame <= f->current
                 && f->current <= (float)f->animation->first_frame)) {
        int life = LIFE(u) - 1;

        if (life < 0)
            life = 0;
        LIFE(u) = life;
    } else if (HP(u) * 100 / LIFE_MAX(u) < 30 && LIFE(u) < LIFE_MAX(u)) {
        if (!(++f->charge & 3))
            IncreaseSpecialPower(u, 1);
    }
    if (f->entry->flags & 0x80)
        f->press++;
    else
        f->press = 0;
    if (f->motion == 77 && f->current == 0.0f)
        f->speed = PAL_SCALE(1.0f) / (150000.0f / (float)(u->bytes[30] * u->bytes[30]));
    if ((f->entry->flags & 0x40) || f->motion == 51) {
        if (++f->hold == 1)
            f->count = 0;
        if (f->controls & 0x3f)
            f->count++;
    } else
        f->hold = 0;
    RenewItemResult(u);
}
