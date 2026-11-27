#include "region.h"
/* Europe turns 12 degrees a step (Japan and the US 10). */
#if DW2_REGION >= DW2_REGION_EU
#define TURN_STEP 0.20943951f
#else
#define TURN_STEP 0.174532935f
#endif
typedef struct Unit{unsigned char pad[0x18];unsigned char unit_id,group_id,pad1[2],inactive,active,pad2[3],flags;unsigned char pad3[0x1e];float desired;unsigned char pad4[0x50];float angle;unsigned char pad5[0x108];float pos[4];unsigned char tail[0xa0];}Unit;
typedef struct Group{Unit unit[9];unsigned char pad[16];}Group;
extern Group*unit_group;extern int get_direction(float*,float*,float*);

/* Wrap an angle into (-pi, pi]; written out at every site in the original. */
#define WRAP_ANGLE(result, value)              \
    if ((value) > 3.1415927f)                  \
        result = (value) - 6.2831855f;         \
    else {                                     \
        result = (value);                      \
        if (result <= -3.1415927f)             \
            result += 6.2831855f;              \
    }

void rotate_force(Unit *u)
{
    if (u->flags & 128) {
        Unit *t = &unit_group[u->group_id].unit[u->unit_id];
        if (!t->inactive && t->active) {
            float dir[4];
            if (!get_direction(dir, u->pos, t->pos)) {
                float raw, delta;
                u->desired = dir[0];
                raw = dir[0] - u->angle;
                WRAP_ANGLE(delta, raw);
                if (delta < -TURN_STEP) {
                    float r, a = u->angle - TURN_STEP;
                    WRAP_ANGLE(r, a);
                    dir[0] = r;
                } else if (delta > TURN_STEP) {
                    float r, a = u->angle + TURN_STEP;
                    WRAP_ANGLE(r, a);
                    dir[0] = r;
                }
                u->angle = dir[0];
            }
        } else
            u->flags &= 127;
    }
}
