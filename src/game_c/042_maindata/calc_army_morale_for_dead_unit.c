#include "042_maindata.h"

typedef struct UnitDef {
    unsigned char pad[16];
    unsigned char rank;
} UnitDef;

typedef struct Unit {
    unsigned char pad0[48];
    unsigned char team;
    unsigned char pad1[9];
    unsigned char army;
    unsigned char pad2[17];
    UnitDef *definition;
} Unit;

extern void change_army_morale(int team, int army, int amount);

void calc_army_morale_for_dead_unit(Unit *unit, int no_penalty, int count)
{
    int i;

    const Army *army = &maindata.army[unit->team][unit->army];
    if (!army->inactive) {
        for (i = 0; i < 12; i++) {
        }
        if (!no_penalty) {
            if (unit->definition->rank >= 5)
                change_army_morale(unit->team, unit->army, -4);
            count--;
        }
        if (count > 0)
            change_army_morale(unit->team, unit->army, -2);
    }
}
