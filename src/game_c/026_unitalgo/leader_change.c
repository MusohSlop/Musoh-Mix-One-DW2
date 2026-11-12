#include "ee_macros.h"
#include "026_unitalgo.h"

#define PI 3.1415927410125732f
#define PI2 6.2831854820251465f

static __inline__ float normalize_angle(float a)
{
    if (a > PI) a -= PI2;
    else if (a <= -PI) a += PI2;
    return a;
}

static __inline__ void set_formation_target(Units *units, float *center, float angle, int type)
{
    UVector v;
    UMatrix m;
    Unit *u;
    int j;

    units->unit[0].dst[0] = angle;
    ee_unit_matrix(&m);
    ee_vu0_rot_matrix_y(&m, &m, angle);
    for (j = 1, u = &units->unit[1]; j < 9; j++, u++) {
        if (u->dead) continue;
        sceVu0ApplyMatrix(&v, &m, &formation_data[type][j]);
        u->dst[0] = center[0] + v.v[0];
        u->dst[1] = center[1] + v.v[2];
    }
}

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
        g->cell[0] = fptosi(u->wx) / 5000;
        g->cell[1] = fptosi(u->wz) / 5000;
        angle = normalize_angle(g->dir * 45.0f * PI / 180.0f);
        if (units->unit[0].kind == 2 || units->unit[0].kind == 3) type = 1;
        else type = 0;
        set_formation_target(units, &g->x, angle, type);
        return;
    }
}
