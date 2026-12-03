#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "ee_macros.h"
#include "026_unitalgo.h"

void leader_algo_retreat_unit(Group *g, Unit *u, Units *units, int enemy)
{
    float target[4];
    float range = 9000000.0f;
    int ok = 1;
    unsigned char found;

    g->retreat -= 8;
    target[0] = g->x;
    target[2] = g->z;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (DW2_REL(g->data)[18] == 8) range = 2250000.0f;
#else
    if (g->data[18] == 8) range = 2250000.0f;
#endif
    if (move_leader_to(u, target, normalize_angle(ee_div_s(g->dir * 45.0f * UA_PI, 180.0f)))) {
        if (check_near_group_detour(g, enemy, &g->target, &found, 1, range)) {
            if (found == 255) g->retreat = 0;
        }
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (!DW2_REL(g->data)[16] || g->retreat <= 0 || !get_move_target(g, &g->x, 1)) ok = 0;
#else
    if (!g->data[16] || g->retreat <= 0 || !get_move_target(g, &g->x, 1)) ok = 0;
#endif
    if (!ok) {
        g->retreat = 0;
        u->mode = 0;
        g->mode = 0;
    }
    set_formation_target(units, &g->x, normalize_angle(ee_div_s(g->dir * 45.0f * UA_PI, 180.0f)),
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
}
