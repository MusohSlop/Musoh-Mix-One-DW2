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

#define WRAP_ANGLE(result, value)              \
    if ((value) > 3.1415927f)                  \
        result = (value) - 6.2831855f;         \
    else {                                     \
        result = (value);                      \
        if (result <= -3.1415927f)             \
            result += 6.2831855f;              \
    }

static inline float Remainder(float angle)
{
    return fmodf(angle, 6.2831855f);
}

void run_frame0(Frame *f)
{
    float blend, add;

    if (f->wait > 0.0f)
        f->wait -= PAL_SCALE(1.0f);
    else {
        f->wait = 0.0f;
        f->current += f->speed;
    }
    if (f->current >= f->end) {
        int m;
        MotionEntry *e;

        if (f->next_motion == 511)
            m = f->entry->next;
        else
            m = f->next_motion;
        e = &f->motions[m];
        if (f->kind != 26 && (unsigned)(unsigned short)f->motion - 79 < 2)
            blend = 0.0f;
        else if (!(e->flags & 0x80000)) {
            if (e->blend)
                blend = -(float)e->blend;
            else
                blend = 0.0f;
        } else if (f->motion != e->next)
            blend = -(float)e->blend;
        else
            blend = 0.0f;
        if (f->active && !(f->entry->flags & 0x800000)) {
            RideInfo *ride = f->ride;
            Frame *body = ride->body;
            RideMount *horse;
            float s, c;

            ee_vu0_sincos(body->angle, &s, &c);
            horse = ride->horse;
            {
                float ddz = horse->dz * c - horse->dx * s;
                float ddx = horse->dz * s + horse->dx * c;

                body->z -= ddz;
                body->x -= ddx;
            }
            horse->dz = 0.0f;
            horse->dx = 0.0f;
            horse->moved = 0;
        }
        if (!(gGameMode & 4) && f->kind != 26) {
            if (!f->rider && m != 82 && m >= 79 && m < 103)
                m = f->alt_motion;
            else if (f->rider && (m < 79 || (unsigned)(m - 103) < 21))
                m = 81;
        }
        set_motion(blend, m, f);
        if (f->entry->flags & 0x4000)
            add = 3.1415927f;
        else if (f->entry->flags & 0x8000)
            add = -1.5707964f;
        else if (f->entry->flags & 0x10000)
            add = 1.5707964f;
        else
            add = 0.0f;
        f->angle = Remainder(f->angle + add);
        {
            float adjustment = add;

            if (f->active) {
                RideInfo *ride = f->ride;

                if (ride->locked == 0) {
                    RideMount *horse = ride->horse;
                    float t, r;

                    t = horse->angle - adjustment;
                    WRAP_ANGLE(r, t);
                    horse->angle = r;
                    horse = ride->horse;
                    t = horse->head_angle + adjustment;
                    WRAP_ANGLE(r, t);
                    horse->head_angle = r;
                }
                if (blend < 0.0f)
                    set_interpolate_motion(f->motion_set, ride, 0, 42, f->entry->flags & 0x4000, 0.0f);
            }
        }
    } else
        revise_angle(f);
    if (!(gGameMode & 4) && !(f->entry->flags & 0x08000000)) {
        if ((gGameMode & 0x12) == 2 && f->kind != 26) {
            switch (f->motion) {
            case 7:
            case 112:
                f->input_direction = f->angle;
                break;
            case 8:
            case 113:
                {
                    float t = f->angle + 3.1415927f, r;

                    WRAP_ANGLE(r, t);
                    f->input_direction = r;
                }
                break;
            case 9:
            case 114:
                {
                    float t = f->angle + -1.5707964f, r;

                    WRAP_ANGLE(r, t);
                    f->input_direction = r;
                }
                break;
            case 10:
            case 115:
                {
                    float t = f->angle + 1.5707964f, r;

                    WRAP_ANGLE(r, t);
                    f->input_direction = r;
                }
                break;
            default:
                f->input_direction = 6.2831855f;
                break;
            }
        }
        check_move(f);
    }
    if (!f->active) {
        float hit[4], d[4];

        ee_copy16(f->prev, &f->pivot_x);
        ee_copy16(&f->pivot_x, &f->x);
        f->pivot_y -= 100.0f;
        if (CollisionDetectLine(hit, d, f->prev, &f->pivot_x, 1)) {
            ee_vsub_xyzw(d, hit, &f->pivot_x);
            f->x += d[0];
            f->z += d[2];
        }
    }
}
