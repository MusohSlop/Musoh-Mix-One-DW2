#include "021_frame.h"

static __inline__ float MinFloat(float a, float b)
{
    return a < b ? a : b;
}

static __inline__ float WrapAngle(float value)
{
    float wrapped;

    if (value > 3.1415927f)
        wrapped = value - 6.2831855f;
    else {
        wrapped = value;
        if (wrapped <= -3.1415927f)
            wrapped += 6.2831855f;
    }
    return wrapped;
}

void revise_angle(Frame *obj)
{
    float raw = obj->direction - obj->angle, diff, remaining;

    if (raw > 3.1415927f)
        diff = raw - 6.2831855f;
    else {
        diff = raw;
        if (diff <= -3.1415927f)
            diff += 6.2831855f;
    }
    remaining = obj->step;
    if (remaining != 0.0f) {
        float speed, amount;

        /* FAKEMATCH: dead second set of remaining (combine folds never & 2 to 0 after flow).
           cse skips the block and forgets remaining, so the step reload in MinFloat's argument
           survives cse1 and cse2 as gcse's single copy of the step load. */
        {
            int never = obj != 0;

            if (never & 2)
                remaining = 0.0f;
        }
        speed = obj->speed;
        amount = MinFloat(speed, obj->step);

        diff = diff * amount / remaining;
        obj->step = remaining - amount;
        obj->angle += diff;
        if (!(obj->entry->flags & 0x800000)) {
            float rel[4], s, c;
            float x = obj->x, px = obj->pivot_x, z = obj->z, pz = obj->pivot_z;
            float dx = x - px, dz = z - pz;

            rel[0] = dx;
            rel[1] = 0.0f;
            rel[2] = dz;
            ee_vu0_sincos(diff, &s, &c);
            obj->x = px + dx * c + dz * s;
            obj->z = pz - dx * s + dz * c;
        }
    }
    obj->angle = WrapAngle(obj->angle);
}
