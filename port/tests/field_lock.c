/* Exercise the game's four-byte lock with both allocators and a real display
   slot past the original 28. No disc or renderer required. */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "022_object.h"
#include "field_slots.h"
#include "disp_slots.h"
#include "pc_mods.h"

void BowLockOn(BowPlayer *player);
BowUnit *gDData;
char *dw2_unit_group;
int dw2_disp_more, dw2_mods[DW2_MOD_COUNT];
unsigned char group_info[2 * 255 * 0x50], dw2_enemy_check[2 * 255 * 16];
void *dw2_big_alloc(unsigned int size) { return calloc(1, size); }
void dw2_log(const char *a, const char *b) { (void)a; (void)b; }
float dw2m_atan2(float y, float x) { return __builtin_atan2f(y, x); }

static void check_slot_shadows(void)
{
    unsigned char *first = (unsigned char *)dw2_unit_group;
    unsigned char *locations[] = {
        first, first + dw2_field_bytes - 1,
        group_info, group_info + sizeof group_info - 1,
        dw2_enemy_check, dw2_enemy_check + sizeof dw2_enemy_check - 1
    };
    unsigned char outside;
    for (unsigned i = 0; i < sizeof locations / sizeof *locations; ++i) {
        assert(*dw2_field_hi(locations[i]) == 0);
        dw2_slot_set(locations[i], 256 * (1 + i % 3) + i);
    }
    for (unsigned i = 0; i < sizeof locations / sizeof *locations; ++i) {
        assert(dw2_slot_get(locations[i]) == 256 * (1 + i % 3) + i);
        *locations[i] = 145;
        assert(dw2_slot_get(locations[i]) == 145);
    }
    dw2_slot_set(&outside, 513);
    assert(dw2_slot_get(&outside) == 1);
}

static void battle(int wide, unsigned index, unsigned member)
{
    /* Group and member strides from the x64 battle. */
    const unsigned stride = 5936, offset = index * stride + member * 656;
    int state = 0;
    BowActor actor = { .aim_x = 0 };
    BowUnitInfo self = {0};
    BowPlayer player = {0};
    BowTarget *target;
    BowUnit *view;
    MOD(UNIT_PERCENT) = wide ? 100 : 0;
    dw2_disp_more = wide ? DISP_UNITS_MAX - 28 : 0;
    dw2_unit_group = dw2_field_open(stride);
    gDData = calloc(DISP_UNITS, sizeof *gDData);
    assert(dw2_unit_group && gDData);
    assert(DW2_FIELD_SLOTS == (wide ? DW2_FIELD_MAX : 145));
    if (wide)
        check_slot_shadows();
    memset(dw2_unit_group, 0, stride * DW2_FIELD_SLOTS);
    assert(offsetof(BowPlayer, lock) == 28 && sizeof player.lock == 4);
    player.actor = &actor;
    player.unit = &gDData[0];
    player.unit->info = &self;
    assert(offset + sizeof *target <= stride * DW2_FIELD_SLOTS);
    target = (BowTarget *)(dw2_unit_group + offset);
    view = &gDData[DISP_UNITS - 1];
    view->info = (BowUnitInfo *)target;
    view->info->kind = view->info->side = view->active = 1;
    view->actor = (BowActor *)((char *)target + 0x50);
    view->screen[2] = 1;
    target->state = &state;
    target->alive = 1;
    target->unit = view;
    target->pos[0] = 1;
    assert(view->actor->state == &state);
    BowLockOn(&player);
    assert(DW2_UNIT_AT(BowTarget, player.lock) == target && actor.aim_y > 1);
#if __SIZEOF_POINTER__ == 8
    assert(player.lock == offset + 1);
#endif

    /* Once retained, the target continues to move outside the search area. */
    view->screen[0] = 2;
    target->pos[0] = -1;
    BowLockOn(&player);
    assert(DW2_UNIT_AT(BowTarget, player.lock) == target && actor.aim_y < -1);
    state = 0x40;
    BowLockOn(&player);
    assert(!player.lock);
    state = 0;
    view->screen[0] = 0;
    BowLockOn(&player);
    assert(player.lock);
    target->state = NULL;
    BowLockOn(&player);
    assert(!player.lock);
    target->state = &state;
    BowLockOn(&player);
    assert(player.lock);
    view->active = 0;
    target->alive = 0;
    BowLockOn(&player);
    assert(!player.lock);
    target->alive = 1;
    target->unit = NULL;
    player.lock = DW2_UNIT_WORD(target);
    BowLockOn(&player);
    assert(!player.lock);
#if __SIZEOF_POINTER__ == 8
    {
        BowTarget *first = (BowTarget *)dw2_unit_group;
        BowTarget *last = (BowTarget *)(dw2_unit_group + (DW2_FIELD_SLOTS - 1) * stride);
        uintptr_t alias = (uintptr_t)target ^ (UINT64_C(1) << 32);
        assert(dw2_field_bytes == stride * DW2_FIELD_SLOTS);
        assert(!DW2_UNIT_WORD((BowTarget *)alias));
        assert(DW2_UNIT_WORD(first) == 1 && DW2_UNIT_AT(BowTarget, 1) == first);
        assert(DW2_UNIT_AT(BowTarget, DW2_UNIT_WORD(last)) == last);
        assert(!DW2_UNIT_AT(BowTarget, dw2_field_bytes - sizeof *target + 2));
        player.lock = UINT32_MAX;
        BowLockOn(&player);
        assert(!player.lock);
        player.lock = DW2_UNIT_WORD(target);
    }
#endif
    dw2_field_close(dw2_unit_group);
#if __SIZEOF_POINTER__ == 8
    assert(!DW2_UNIT_AT(BowTarget, player.lock));
#endif
    dw2_unit_group = NULL;
    free(gDData);
}

int main(void)
{
    battle(0, 0, 0);
    battle(1, 286, 0);  /* player's crash */
    battle(0, 143, 8);
    battle(1, 370, 3);  /* reproduction with the heap far from the field */
    battle(1, DW2_FIELD_MAX - 1, 8);
    printf("field lock (%u-bit): PASS\n", (unsigned)sizeof(void *) * 8);
    return 0;
}
