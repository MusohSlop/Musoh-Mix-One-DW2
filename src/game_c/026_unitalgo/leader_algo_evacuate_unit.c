#include "ee_macros.h"
#include "026_unitalgo.h"

static __inline__ int move_leader_to(Unit *u, float *target, float dir)
{
    signed char cell[2];
    int mode, arrived, done;
    float angle = dir;

    mode = 2;
    done = 0;
    arrived = 0;
    cell[0] = fptosi(target[0]) / 1000;
    cell[1] = fptosi(target[2]) / 1000;
    if (block_data[cell[0]][cell[1]] & 0x82) mode = 1;
    if (!reach_pos_unit(u, target)) move_to_target_org(u, target, mode);
    else arrived = 1;
    if (arrived) {
        if (*u->status & 0x08000000) {
            if (u->mount->kind < 7 && rotate_direction_unit(u, angle)) done = 1;
        } else if (rotate_direction_unit(u, angle)) done = 1;
    }
    return done;
}

void leader_algo_evacuate_unit(Group *g, Unit *u, Units *units)
{
    float target[4];

    target[0] = g->x;
    target[2] = g->z;
    if (move_leader_to(u, target, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f)))
        move_base(g, g->base, 1);
    set_formation_target(units, &g->x, normalize_angle(g->dir * 45.0f * UA_PI / 180.0f),
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
}
