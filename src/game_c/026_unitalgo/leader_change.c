#include "ee_macros.h"
#include "026_unitalgo.h"

void leader_change(Group *g, Units *units)
{
    int i, type;
    Unit *u;
    float angle;

    i = units->leader;
    for (u = &units->unit[i]; i < 9; i++, u++) {
        if (u->dead && !u->visible) continue;
        units->leader = i;
        if (g->mode == 4) {
            g->x = u->pos[0];
            g->z = u->pos[2];
        }
        g->cell2[0] = fptosi(u->wx) / 5000;
        g->cell2[1] = fptosi(u->wz) / 5000;
        angle = normalize_angle(g->dir * 45.0f * UA_PI / 180.0f);
        if (units->unit[0].kind == 2 || units->unit[0].kind == 3) type = 1;
        else type = 0;
        set_formation_target(units, &g->x, angle, type);
        return;
    }
}
