#include "022_object.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the lock is read and written through dw2_fileptr.h (x86-64: a heap offset in the 4-byte slot; 022_object.h) */
void BowLockOn(BowPlayer *player)
{
    BowTarget *target = DW2_HEAP_AT(BowTarget, player->lock);
    BowUnit *self = player->unit;
    BowActor *actor = player->actor;
    BowUnit *unit;

    if (target) {
        if (!target->alive || (*target->state & 0x2440)) {
            player->lock = 0;
            unit = 0;
        } else
            unit = target->unit;
    } else
        unit = 0;
    if (!unit) {
        BowUnit *units;
        float best = 2.0f;
        int i, found = DISP_UNITS;

        unit = gDData;
        units = unit;
        for (i = 0; i < DISP_UNITS; i++, unit++) {
            if (unit->active && unit->info->kind && unit->info->side != self->info->side
                && !(*unit->actor->state & 0x2440)) {
                float x = ee_fabs_mask(unit->screen[0]) / unit->screen[2];
                float y = ee_fabs_mask(unit->screen[1]) / unit->screen[2];

                if (!(x > 0.5f) && !(y > 0.7f) && x + y < best) {
                    best = x + y;
                    found = i;
                }
            }
        }
        if (found < DISP_UNITS) {
            unit = &units[found];
            player->lock = DW2_HEAP_WORD((BowTarget *)unit->info);
        } else
            unit = 0;
    }
    if (unit) {
        float vec[4], dist;
        BowTarget *lock = DW2_HEAP_AT(BowTarget, player->lock);

        ee_vsub_xyzw(vec, lock->pos, actor->pos);
        dist = ee_vu0_dist3d(lock->pos, actor->pos);
        actor->aim_x = ee_vu0_atan2(-vec[1], dist);
        actor->aim_y = ee_vu0_atan2(vec[0], vec[2]);
    }
}
#else
void BowLockOn(BowPlayer *player)
{
    BowTarget *target = player->lock;
    BowUnit *self = player->unit;
    BowActor *actor = player->actor;
    BowUnit *unit;

    if (target) {
        if (!target->alive || (*target->state & 0x2440)) {
            player->lock = 0;
            unit = 0;
        } else
            unit = target->unit;
    } else
        unit = 0;
    if (!unit) {
        BowUnit *units;
        float best = 2.0f;
        int i, found = DISP_UNITS;

        unit = gDData;
        units = unit;
        for (i = 0; i < DISP_UNITS; i++, unit++) {
            if (unit->active && unit->info->kind && unit->info->side != self->info->side
                && !(*unit->actor->state & 0x2440)) {
                float x = ee_fabs_mask(unit->screen[0]) / unit->screen[2];
                float y = ee_fabs_mask(unit->screen[1]) / unit->screen[2];

                if (!(x > 0.5f) && !(y > 0.7f) && x + y < best) {
                    best = x + y;
                    found = i;
                }
            }
        }
        if (found < DISP_UNITS) {
            unit = &units[found];
            player->lock = (BowTarget *)unit->info;
        } else
            unit = 0;
    }
    if (unit) {
        float vec[4], dist;
        BowTarget *lock = player->lock;

        ee_vsub_xyzw(vec, lock->pos, actor->pos);
        dist = ee_vu0_dist3d(lock->pos, actor->pos);
        actor->aim_x = ee_vu0_atan2(-vec[1], dist);
        actor->aim_y = ee_vu0_atan2(vec[0], vec[2]);
    }
}
#endif
