/* horse.c: RideHorse */
#include "ee_macros.h"
#include "034_horse.h"

int RideHorse(HorseUnit *unit, HorseInfo *horse)
{
    HorseFrame *frame = &unit->frame;

    if (frame->horse)
        return 1;
    if (!horse) {
        HorseInfo *h = gHorseInfoTop;
        int i, free = HORSE_MAX;

        for (i = 0; i < HORSE_MAX; i++, h++) {
            if (!h->used)
                free = i;
            if (h->rider == unit)
                break;
        }
        if (i >= HORSE_MAX) {
            if (free != HORSE_MAX) {
                horse = &gHorseInfoTop[free];
                horse->number = unit->id % 10;
                ee_copy16(horse->older, frame->previous);
                ee_copy16(horse->previous, frame->previous);
                ee_copy16(horse->position, frame->position);
                ee_copy16(horse->rotation, frame->rotation);
            }
        } else
            horse = h;
    } else if (horse->rider)
        horse = 0;
    if (horse) {
        frame->horse = horse;
        if (!frame->locked && (!(gGameMode & 6) || (gGameMode & 0x10))) {
            set_motion(0.0f, 81, frame);
            ee_copy16(horse->position, frame->position);
            ee_copy16(horse->rotation, frame->rotation);
        }
        horse->rider = unit;
        horse->used = 1;
        unit->kind = 4;
        return 1;
    }
    return 0;
}
