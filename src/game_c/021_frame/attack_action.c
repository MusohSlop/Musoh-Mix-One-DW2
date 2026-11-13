/* frame.c: attack_action. Searches the current animation's 64 chain entries (last first) for one
   whose conditions hold and queues it as the next motion. */
#include "021_frame.h"

#define LIFE(u) (*(short *)&(u)->bytes[18])
#define LIFE_MAX(u) (*(short *)&(u)->bytes[16])

int attack_action(FrameUnit *unit)
{
    Frame *f = &unit->frame;
    int flags = f->entry->flags;
    int buffered;
    short motion;
    float limit, speed, cur;
    int done;
    int i;
    Animation *a;

    buffered = LIFE(unit) >= LIFE_MAX(unit) && (flags & 0x400000);
    motion = f->motion;
    if (f->motion >= 128) {
        limit = (float)f->animation->window;
        speed = f->speed;
    } else if (flags & 4) {
        speed = f->speed;
        limit = f->current + speed;
    } else {
        limit = f->current;
        speed = f->speed;
    }
    cur = f->current;
    done = 0;
    if (cur < limit || buffered) {
        a = &f->animations[63];
        for (i = 63; i >= 0; i--, a--) {
            if (a->flags & 0x80)
                continue;
            if (a->cond == 0)
                continue;
            if (a->cond < 0) {
                if (a->from == motion && (a->flags & 8) && LIFE(unit) <= 0)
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
                limit = cur + speed;
                LIFE(unit) -= 100;
                break;
            }
            if (a->flags & 0x20) {
                if (!(flags & 0x80))
                    continue;
                if (f->press < 120)
                    continue;
                break;
            }
            if ((a->flags & 0x40) && motion < 128) {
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
            if (a->from == motion)
                break;
            if (a->from != 0)
                continue;
            if (motion == 140)
                break;
            if (motion < 128)
                break;
        }
        if (i >= 0 && cur < limit && ((a->flags & 9) || f->next_motion == 511)) {
            f->next_motion = i + 128;
            if ((float)f->motion_set->frames < limit)
                f->end = (float)f->motion_set->frames;
            else
                f->end = limit;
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
    if (f->end == cur + speed && f->next_motion != 511
        && (f->animations[f->next_motion - 128].flags & 0x2000) && !(f->input.half[0] & 2)) {
        f->next_motion = 511;
        f->end = (float)f->motion_set->frames;
    }
    return done;
}
