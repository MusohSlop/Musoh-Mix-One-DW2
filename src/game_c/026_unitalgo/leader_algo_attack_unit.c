#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "ee_macros.h"
#include "026_unitalgo.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
#include "region.h"
/* Europe (50 Hz): frame counts are x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif

void leader_algo_attack_unit(Group *g, Unit *u, Units *units, int enemy)
{
    float center[4];
    float target[4];
    float angle;
    EnemyCheck *e = &enemy_for_check[g->target];
    int done = 0;

    if (!e->busy && check_influence(g, e, 1)) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        if (DW2_REL(g->data)[18] != 4) {
#else
        if (g->data[18] != 4) {
#endif
            g->ex = e->x;
            g->ez = e->z;
            if (get_move_target(g, &e->x, 1) || !e->active) {
                target[0] = g->ex;
                target[2] = g->ez;
                move_to_target_org(u, target, e->speed);
            } else {
                done = !(u->kind == 2 || u->kind == 3);
            }
        }
    } else {
        done = 1;
    }
    if (done) {
        g->mode = 0;
        u->mode = 0;
        WRAP_ANGLE(angle, ee_div_s(group_info[units->side][units->index].dir * 45.0f * UA_PI, 180.0f));
        center[0] = g->x;
        center[1] = g->z;
    } else {
        if (check_start_battle(g, enemy, 1)) {
            g->timer = FR(240);
            DW2_SLOT_SET(u->enemy, DW2_SLOT(group_info[enemy][g->target].unit_index));
            u->mode = 2;
            g->mode = 2;
        }
        target[0] = g->ex;
        target[2] = g->ez;
        if (get_direction(&angle, u->pos, target)) angle = u->desiredHeading;
        center[0] = u->pos[0];
        center[1] = u->pos[2];
    }
    set_formation_target(units, center, angle,
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
}
