#include "ee_macros.h"
#include "026_unitalgo.h"
#include "region.h"
/* Europe (50 Hz): frame counts are x5/6. */
#if DW2_REGION >= DW2_REGION_EU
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
        if (g->data[18] != 4) {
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
            u->enemy = group_info[enemy][g->target].unit_index;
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
