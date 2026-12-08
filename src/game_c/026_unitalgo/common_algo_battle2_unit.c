#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "ee_macros.h"
#include "026_unitalgo.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */

void common_algo_battle2_unit(Group *g, Unit *u, Units *units, int enemy)
{
    float center[4];
    signed char block[2];
    int ei = DW2_SLOT(group_info[enemy][g->target].unit_index);
    int found;
    Unit *t;

    if (u->index == units->leader) {
        if (ei == 145 || !check_contact_group(g, g->target, 1)) {
            g->mode = 1;
            u->mode = 1;
            u->target = 9;
            u->attack = 4;
            u->range = 1000000.0f;
            u->face = 0.0f;
            center[0] = (group_info[enemy] + g->target)->px;
            center[1] = (group_info[enemy] + g->target)->pz;
            set_formation_target(units, center, u->desiredHeading,
                                 units->unit[0].kind == 2 || units->unit[0].kind == 3);
            return;
        }
        if (u->index == units->leader) {
            if (u->kind != 2 && u->kind != 3) g->retreat += 8;
            if (g->retreat > 6000) {
                u->attack = 4;
                u->range = 1000000.0f;
                g->retreat = 6000;
                g->mode = 3;
                u->mode = 4;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if ((!g->unknown || units->data[18] == 1 || units->data[18] == 3 || DW2_REL(g->data)[18] == 6)
#else
                if ((!g->unknown || units->data[18] == 1 || units->data[18] == 3 || g->data[18] == 6)
#endif
                    && *(unsigned short *)g->cell == *(unsigned short *)g->cell2) {
                    block[0] = g->cell2[0] - dir_to_block[g->dir][0];
                    block[1] = g->cell2[1] - dir_to_block[g->dir][2];
                    if (!move_base(g, (unsigned char *)block, 1)) {
                        g->retreat = 0;
                        g->mode = 0;
                        u->mode = 0;
                    }
                }
                center[0] = g->x;
                center[1] = g->z;
                set_formation_target(units, center,
                                     normalize_angle(((g->dir * 45.0f * UA_PI) / (180.0f))),
                                     units->unit[0].kind == 2 || units->unit[0].kind == 3);
            }
        }
    }
    found = 0;
    if (u->enemy < 145 && u->target < 9) {
        t = &unit_group[DW2_SLOT(u->enemy)].unit[u->target];
        found = check_contact_unit(g, u, units, t) != 0;
    } else {
        t = unit_group->unit;
    }
    if (found) {
        if (u->stance < 2) {
            if (u->kind == 2 || u->kind == 3) battle_algo_unit_archer(g, u, units, t);
            else if (u->kind == 4) battle_algo_unit_cavarly(g, u, units, t);
            else battle_algo_unit(g, u, units, t);
        } else {
            move_to_target_org(u, units->unit[units->leader].pos, units->unit[units->leader].speed);
        }
    } else {
        DW2_SLOT_SET(u->enemy, DW2_SLOT(units->unit[units->leader].enemy));
        u->mode = 2;
        u->attack = 4;
        u->range = 1000000.0f;
        u->face = 0.0f;
        if (t->dead && !t->visible) u->target = 9;
    }
}
