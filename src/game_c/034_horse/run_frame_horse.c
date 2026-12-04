/* horse.c: run_frame_horse */
#include "034_horse.h"

extern void revise_motion_pos(HorseLink *);
extern float revise_motion_dir(HorseInfo *);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_interpolate_motion(void *, HorseLink *, int, int, float);
#define set_interpolate_motion(m, l, f, e, flag, t) (set_interpolate_motion)(m, l, f, e, t)   /* (the definition takes no flag) */
#else
extern void set_interpolate_motion(int, HorseLink *, int, int, int, float);
#endif

#define WRAP_ANGLE(result, value)              \
    if ((value) > 3.1415927f)                  \
        result = (value) - 6.2831855f;         \
    else {                                     \
        result = (value);                      \
        if (result <= -3.1415927f)             \
            result += 6.2831855f;              \
    }

void run_frame_horse(HorseInfo *horse)
{
    int motion;
    float start, dir;
    HorseMotionEntry *entry;
    HorseLink *link;

    horse->frame += horse->speed;
    if (horse->end <= horse->frame) {
        if (horse->next == 511)
            motion = horse->motion->next;
        else
            motion = horse->next;
        entry = &horse->table[motion];
        if (entry->flags & 0x1c000)
            start = 0.0f;
        else if (!(entry->flags & 0x80000)) {
            if (entry->blend)
                start = -(float)entry->blend;
            else
                start = 0.0f;
        } else if (horse->current != entry->link)
            start = -(float)entry->blend;
        else
            start = 0.0f;
        if (horse->displayed && !(horse->motion->flags & 0x800000) && horse->link && horse->link->active)
            revise_motion_pos(horse->link);
        set_motion(start, motion, horse);
        dir = revise_motion_dir(horse);
        if (horse->displayed) {
            link = horse->link;
            {
                HorseLink *model = link->model;
                float r, raw = model->yaw - dir;
                WRAP_ANGLE(r, raw);
                model->yaw = r;
            }
            {
                HorseLink *model = link->model;
                float r, raw = model->neck + dir;
                WRAP_ANGLE(r, raw);
                model->neck = r;
            }
            if (start < 0.0f)
                set_interpolate_motion(horse->motion_data, link, 0, link->frames - 1, 0, 0.0f);
        }
    }
}
