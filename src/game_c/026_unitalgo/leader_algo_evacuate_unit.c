#include "ee_macros.h"
#include "026_unitalgo.h"

void leader_algo_evacuate_unit(Group *g, Unit *u, Units *units)
{
    float target[4];

    target[0] = g->x;
    target[2] = g->z;
    if (move_leader_to(u, target, normalize_angle(ee_div_s(g->dir * 45.0f * UA_PI, 180.0f))))
        move_base(g, g->base, 1);
    set_formation_target(units, &g->x, normalize_angle(ee_div_s(g->dir * 45.0f * UA_PI, 180.0f)),
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
}
