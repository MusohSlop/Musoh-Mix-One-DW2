#include "region.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
/* Europe turns 12 degrees a step (Japan and the US 10). */
#if DW2_PAL
#define TURN_STEP 0.20943951f
#else
#define TURN_STEP 0.174532935f
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[0x18];unsigned char unit_id,group_id,pad1[2],inactive,active,pad2[3],flags;unsigned char pad3[0x1e];float desired;unsigned char pad4[44]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad4_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_pad4_8c_90[4];float angle;unsigned char pad5[120]; void *dw2_p110[3]; unsigned char dw2_pad5_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad5_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];unsigned char tail[76]; void *dw2_p1fc; unsigned char dw2_tail_200[28]; void *dw2_p21c; unsigned char dw2_tail_220[48];}Unit;
#else
typedef struct Unit{unsigned char pad[0x18];unsigned char unit_id,group_id,pad1[2],inactive,active,pad2[3],flags;unsigned char pad3[0x1e];float desired;unsigned char pad4[0x50];float angle;unsigned char pad5[0x108];float pos[4];unsigned char tail[0xa0];}Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Group{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Unit unit[9];unsigned char pad[12]; void *dw2_p14dc;}Group;
#else
typedef struct Group{Unit unit[9];unsigned char pad[16];}Group;
#endif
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
        Unit *t = &unit_group[DW2_SLOT(u->group_id)].unit[u->unit_id];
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
