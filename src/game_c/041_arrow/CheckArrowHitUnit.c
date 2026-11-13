#include "041_arrow.h"

void CheckArrowHitUnit(void)
{
    Arrow *arrow = gArrowBuf;
    ArrowUnit *unit;
    ArrowUnitInfo *owner;
    int i, j;

    for (i = 0; i < ARROW_MAX; i++, arrow++) {
        if (arrow->active && (owner = arrow->owner)) {
            unit = gDData;
            for (j = 0; j < ARROW_UNIT_MAX; j++, unit++) {
                if (unit->active && !(*unit->actor->state & 0x2000)) {
                    float dist = ee_vu0_dist3d(arrow->pos, unit->actor->pos);

                    if (j < ARROW_HIT_UNIT_MAX && dist <= 50.0f) {
                        if (owner->side != unit->info->side)
                            set_damage2(owner, unit->info, &gAtkDataArrow[arrow->attack]);
                        arrow->active = 0;
                        msSeOn3D(unit->info->kind != 0, 12, (rand() % 4 + 58) & 0xff, unit->actor->pos);
                        break;
                    }
                }
            }
        }
    }
}
