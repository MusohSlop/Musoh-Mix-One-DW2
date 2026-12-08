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

void player_algo_manual(Unit *u, Group *g, Units *units)
{
    int enemy, cx;
    unsigned char found;

    if (gGameMode & 8) return;
    g->x = g->px = u->wx;
    g->z = g->pz = u->wz;
    enemy = g->side ^ 1;
    {
        float r;
        if (u->desiredHeading > UA_PI) r = u->desiredHeading - UA_PI2;
        else {
            r = u->desiredHeading;
            if (r <= -UA_PI) r += UA_PI2;
        }
        g->angle = r;
    }
    g->cell[0] = cx = fptosi(u->wx) / 5000;
    g->cell[1] = fptosi(u->wz) / 5000;
    g->cell2[0] = u->cell[0] = cx;
    g->cell2[1] = u->cell[1] = g->cell[1];
    u->block[0] = fptosi(u->wx) / 1000;
    u->block[1] = fptosi(u->wz) / 1000;
    if (u->extra && (u->extra->flags & 8)) g->health = u->speed = 2;
    else g->health = u->speed = 1;
    set_formation_target(units, &g->px, g->angle,
                         units->unit[0].kind == 2 || units->unit[0].kind == 3);
    switch (u->mode) {
    case 0:
        if (check_near_group_detour(g, enemy, &g->target, &found, 1, 64000000.0f)) {
            if (found == 255) {
                u->mode = 1;
                g->mode = 1;
            }
        }
        break;
    case 1:
        if (check_near_group_detour(g, enemy, &g->target, &found, 1, 64000000.0f)) {
            if (found == 255) {
                if (check_start_battle(g, enemy, 1)) {
                    g->mode = 2;
                    g->timer = FR(240);
                    DW2_SLOT_SET(u->enemy, DW2_SLOT(group_info[enemy][g->target].unit_index));
                    u->mode = 2;
                    g->mode = 2;
                }
            } else {
                u->mode = 0;
                g->mode = 0;
            }
        } else {
            u->mode = 0;
            g->mode = 0;
        }
        break;
    case 2:
        if (!check_contact_group(g, g->target, 1)) {
            g->mode = 1;
            u->mode = 1;
        }
        break;
    default:
        g->mode = 0;
        u->mode = 0;
        break;
    }
    g->value = u->value;
}
