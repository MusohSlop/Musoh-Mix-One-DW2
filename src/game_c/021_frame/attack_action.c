/* frame.c: attack_action. Searches the current animation's 64 chain entries (last first) for one
   whose conditions hold and queues it as the next motion. */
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
#include "region.h"

#if DW2_REGION >= DW2_REGION_EU
extern int fptosi(float);
/* Europe (50 Hz): the speed step is fractional, so the end frame is compared with the truncated next frame. */
#define NEXT_FRAME(f) ((float)fptosi((f)->current + (f)->speed))
#else
#define NEXT_FRAME(f) ((f)->current + (f)->speed)
#endif

#define LIFE(u) (*(short *)&(u)->bytes[18])
#define LIFE_MAX(u) (*(short *)&(u)->bytes[16])

static inline int power_full(FrameUnit *unit)
{
    return LIFE(unit) >= LIFE_MAX(unit);
}

int attack_action(FrameUnit *unit)
{
    Frame *f = &unit->frame;
    int flags = f->entry->flags;
    int buffered;
    float limit;
    int done;
    int i;
    Animation *a;

    buffered = power_full(unit) && (flags & 0x400000);
    if (f->motion >= 128)
        limit = (float)f->animation->window;
    else if (flags & 4)
        limit = f->current + f->speed;
    else
        limit = f->current;
    done = 0;
    if (f->current < limit || buffered) {
        a = &f->animations[63];
        for (i = 63; i >= 0; i--, a--) {
            if (a->flags & 0x80)
                continue;
            if (a->cond == 0)
                continue;
            if (a->cond < 0) {
                if (a->from == f->motion && (a->flags & 8) && LIFE(unit) <= 0)
                    break;
                if (-a->cond & (f->controls >> 10))
                    continue;
            } else if ((f->controls & a->cond) != a->cond)
                continue;
            if ((a->flags & 1) && (f->entry->flags & 0x20))
                continue;
            if (a->flags & 0x400) {
                if (!(f->entry->flags & 0x08000000))
                    continue;
            } else if (f->entry->flags & 0x08000000)
                continue;
            if (a->from == 16 && !(f->controls & 0x4000))
                continue;
            if ((a->flags & 8) && a->cond >= 0) {
                if (!buffered)
                    continue;
                limit = f->current + f->speed;
                LIFE(unit) -= 100;
                break;
            }
            if (a->flags & 0x20) {
                if (!(flags & 0x80))
                    continue;
                if (f->press >= 120)
                    break;
                continue;
            }
            if ((a->flags & 0x40) && f->motion < 128) {
                float vy;

                if (!(flags & 0x20))
                    continue;
                vy = f->vy;
                if (!(vy >= 0.0f) && !(f->y <= f->ground_y - 50.0f))
                    continue;
                if (vy > 0.0f)
                    f->vy = vy * 0.5f;
                else
                    f->vy = 0.0f;
                break;
            }
            if (a->from == f->motion)
                break;
            if (a->from != 0)
                continue;
            if (f->motion == 140)
                break;
            if (f->motion < 128)
                break;
        }
        if (i >= 0 && f->current < limit && ((a->flags & 9) || f->next_motion == 511)) {
            f->next_motion = i + 128;
            f->end = (float)f->motion_set->frames < limit ? (float)f->motion_set->frames : limit;
            done = 1;
            if (a->from == 16) {
                int life;

                f->distance = 100.0f;
                f->target_direction = f->direction;
                life = LIFE(unit) - 50;
                if (life < 0)
                    life = 0;
                LIFE(unit) = life;
            }
        }
    }
    if (f->end == NEXT_FRAME(f) && f->next_motion != 511
        && (f->animations[f->next_motion - 128].flags & 0x2000) && !(f->input.half[0] & 2)) {
        f->next_motion = 511;
        f->end = (float)f->motion_set->frames;
    }
    return done;
}
