#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "ee_macros.h"
#include "026_unitalgo.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */

typedef struct BattleUnitDefinition {
    unsigned char pad00[0x12];
    unsigned char type;
    unsigned char pad13[0x0d];
} BattleUnitDefinition;

#define BATTLE_UNIT_TYPE(units) (((const BattleUnitDefinition *)(units)->data)->type)

static __inline__ void reset_unit_attack(Unit *u)
{
    u->mode = 1;
    u->target = 9;
    u->attack = 4;
    u->range = 1000000.0f;
    u->face = 0.0f;
}

void common_algo_battle1_unit(Group *g, Unit *u, Units *units, int enemy)
{
    int ei = DW2_SLOT(group_info[enemy][g->target].unit_index);
    int e, i, found;
    Unit *p, *t, *t0;
    float center[4];
    float angle;
    float heading;

    if (u->index == units->leader) {
        if (DW2_OFF_FIELD(ei) || !check_contact_group(g, g->target, 1)) {
            g->mode = 1;
            reset_unit_attack(u);
            center[0] = u->pos[0];
            heading = u->desiredHeading;
            center[1] = u->pos[2];
            set_formation_target(units, center, heading,
                                 units->unit[0].kind == 2 || units->unit[0].kind == 3);
            return;
        }
    }
    if (ei == 145) {
        reset_unit_attack(u);
        return;
    }
    if (u->enemy == 145) DW2_SLOT_SET(u->enemy, ei);
    e = DW2_SLOT(u->enemy);
    found = 0;
    for (i = 0, p = unit_group[e].unit; i < 9; p++, i++) {
        if (check_contact_unit(g, u, units, p)) {
            u->target = i;
            found = 1;
            DW2_SLOT_SET(u->enemy, e);
            break;
        }
    }
    if (found) {
        if (BATTLE_UNIT_TYPE(units) != 4) {
            t = &unit_group[DW2_SLOT(u->enemy)].unit[u->target];
            move_to_target_org(u, t->pos, t->speed);
        }
        if (u->index == units->leader) g->mode = 2;
        u->mode = 3;
        u->wait = 0;
        u->aflags &= 0xfe;
        return;
    }
    DW2_SLOT_SET(u->enemy, ei);
    switch (check_near_unit(u, units, ei)) {
    case 0:
        if (BATTLE_UNIT_TYPE(units) == 4) return;
        /* FAKEMATCH: integer sum keeps the original operand order (target offset + (group index
           product + unit_group)), which the pointer form expands the other way round. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        t0 = (Unit *)(u->target * sizeof(Unit) + (__INTPTR_TYPE__)(ei * sizeof(Units) + (__INTPTR_TYPE__)unit_group));
#else
        t0 = (Unit *)(u->target * sizeof(Unit) + (int)(ei * sizeof(Units) + (int)unit_group));
#endif
        if (u->kind != 2 && u->kind != 3) {
            if (u->attack < 3 || (u->index && MOD_AI_TYPE(u->action) == 6)) u->order |= 0x14000;
            else u->order |= 0x4000;
        } else if (u->attack < 2) {
            u->order |= 0x14000;
        } else {
            u->order |= 0x4000;
        }
        if (!get_direction(&angle, u->pos, t0->pos)) {
            u->aflags |= 0x80;
            u->face = angle;
        }
        shift_move_90_same_dir(u);
        return;
    case 1:
    case 2:
        if (BATTLE_UNIT_TYPE(units) == 4) return;
        {
            float *tpos;
            unsigned char tspeed;
            float a2;
            t = &unit_group[ei].unit[u->target];
            tspeed = t->speed;
            tpos = t->pos;
            if (u->motion >= 128) return;
            u->order |= 0x4000;
            if (!get_direction(&a2, u->pos, tpos)) {
                u->aflags |= 0x80;
                u->face = a2;
            }
            move_to_target_org(u, tpos, tspeed);
        }
        return;
    case 3:
        if (BATTLE_UNIT_TYPE(units) == 4) return;
        t = &unit_group[ei].unit[u->target];
        move_to_target_org(u, t->pos, t->speed);
        return;
    }
}
