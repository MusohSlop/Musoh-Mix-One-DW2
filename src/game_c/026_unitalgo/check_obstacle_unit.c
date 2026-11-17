#include "ee_macros.h"
#include "026_unitalgo.h"

#define DistanceSquared(a, b) \
    (((a)[0] - (b)[0]) * ((a)[0] - (b)[0]) + \
     ((a)[1] - (b)[1]) * ((a)[1] - (b)[1]) + \
     ((a)[2] - (b)[2]) * ((a)[2] - (b)[2]))

static __inline__ float WrapAngle(float angle)
{
    float wrapped;
    if (angle > 3.1415927410125732f) wrapped = angle - 6.2831854820251465f;
    else if (angle <= -3.1415927410125732f) wrapped = angle + 6.2831854820251465f;
    else wrapped = angle;
    return wrapped;
}

static __inline__ float AbsAngle(float value)
{
    return sdk_abs(value);
}

int check_obstacle_unit(Unit *unit, Units *group, float *target)
{
    int result = 0, i;
    float distance, limit, angle;

    if (unit->index && unit->action == 6) {
        Unit *units;
        units = group->unit;
        distance = DistanceSquared(unit->pos, target);
        limit = 0.7853981852531433f;
        if ((unsigned)(unit->kind - 2) < 2) limit = 0.1745329350233078f;
        i = 0;
        do {
            if (!units->dead && unit->index != i) {
                if (get_direction(&angle, unit->pos, units->pos)) {
                    result = 1;
                    break;
                }
                angle = unit->desiredHeading - angle;
                if (AbsAngle(WrapAngle(angle)) < 1.2217305898666382f) {
                    float other_distance = DistanceSquared(unit->pos, units->pos);
                    if ((AbsAngle(WrapAngle(angle)) < limit || other_distance <= 150.0f) &&
                        other_distance <= distance) {
                        result = 1;
                        break;
                    }
                }
            }
            units++;
            i++;
        } while (i < 9);
    }
    return result;
}
