#include "ee_macros.h"
#include "026_unitalgo.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */

static __inline__ float WrapAngle(float angle)
{
    float wrapped;
    if (angle > 3.1415927410125732f) wrapped = angle - 6.2831854820251465f;
    else if (angle <= -3.1415927410125732f) wrapped = angle + 6.2831854820251465f;
    else wrapped = angle;
    return wrapped;
}

int check_near_unit(Unit *unit, Units *ownGroup, int targetGroup)
{
    Units *enemy = &unit_group[targetGroup];
    Unit *target;
    int longRange = 0, selected = 9, result, i;
    float nearest, angle, dx, dy, dz, distance;
    unsigned char kind = unit->kind;

    switch (kind) {
    case 2:
        nearest = 36000000.0f;
        longRange = 1;
        break;
    case 3:
        nearest = 36000000.0f;
        longRange = 1;
        break;
    default:
        nearest = 360000.0f;
        longRange = 0;
    }
    result = 2;
    target = enemy->unit;
    for (i = 0; i < 9; i++, target++) {
        if (!target->dead || target->visible) {
            if (!get_direction(&angle, unit->pos, target->pos)) {
                angle = unit->desiredHeading - angle;
                if (sdk_abs(WrapAngle(angle)) < 0.7853981852531433f) {
                    dx = unit->pos[0] - target->pos[0];
                    dy = unit->pos[1] - target->pos[1];
                    dz = unit->pos[2] - target->pos[2];
                    distance = dx * dx + dy * dy + dz * dz;
                    if (distance <= nearest) {
                        nearest = distance;
                        selected = i;
                        result = 1;
                    }
                }
            } else {
                selected = i;
                nearest = 0;
                result = 1;
                break;
            }
        }
    }
    if (result == 1) {
        target = &enemy->unit[selected];
        dx = unit->pos[0] - target->pos[0];
        dz = unit->pos[2] - target->pos[2];
        distance = dx * dx + dz * dz;
        if (distance > 25000000.0f) {
            int mask = unit->speed == 1 ? 0x26 : 0x16;
            if (mask & CollisionDetectUnitLine(unit->pos, target->pos, longRange)) result = 3;
        }
    }
    if (result != 3 && unit->index) {
        Unit *units = ownGroup->unit;
        for (i = 0; i < 9; i++, units++) {
            if (!units->dead && unit->index != i) {
                if (!get_direction(&angle, unit->pos, units->pos)) {
                    angle = unit->desiredHeading - angle;
                    if (sdk_abs(WrapAngle(angle)) < 1.2217305898666382f) {
                        dx = unit->pos[0] - units->pos[0];
                        dy = unit->pos[1] - units->pos[1];
                        dz = unit->pos[2] - units->pos[2];
                        distance = dx * dx + dy * dy + dz * dz;
                        if ((sdk_abs(WrapAngle(angle)) < 0.7853981852531433f || distance <= 150.0f) &&
                            distance <= nearest) {
                            result = 0;
                            break;
                        }
                    }
                } else {
                    result = 0;
                    break;
                }
            }
        }
    }
    if (result == 1 || result == 3) {
        unit->target = selected;
        DW2_SLOT_SET(unit->enemy, targetGroup);
    } else if (result == 0) {
        unsigned char leader = enemy->leader;
        DW2_SLOT_SET(unit->enemy, targetGroup);
        unit->target = leader;
    }
    if (result == 2) {
        int found, index;
        if (unit->target == 9) {
            if (!unit->index) unit->target = 0;
            else if (unit->index % 2) unit->target = unit->index + 1;
            else unit->target = unit->index - 1;
        }
        index = unit->target;
        found = 0;
        target = &enemy->unit[index];
        if (index == 0 || (target->dead && !target->visible)) {
            selected = index;
            for (i = 0; i < 9; i++) {
                Unit *t;
                selected %= 9;
                t = &enemy->unit[selected];
                if (!t->dead && t->visible) {
                    unit->target = selected;
                    found = 1;
                    break;
                }
                selected++;
            }
        } else {
            found = 1;
        }
        if (found) {
            target = &enemy->unit[unit->target];
            dx = unit->pos[0] - target->pos[0];
            dz = unit->pos[2] - target->pos[2];
            distance = dx * dx + dz * dz;
            if (distance > 25000000.0f) {
                found = unit->speed == 1 ? 0x26 : 0x16;
                if (found & CollisionDetectUnitLine(unit->pos, target->pos, longRange)) result = 3;
            }
        }
    }
    return result;
}
