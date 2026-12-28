/* The real attack loop with synthetic display slots. No scene or game data. */
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "pc_mods.h"
#include "../../src/game_c/028_attack/CheckAttack.c"

int gMaxDispCnt, dw2_mods[DW2_MOD_COUNT];
Player gPlayerData;
DData *gDData;
static int calls[DISP_UNITS_MAX];
static unsigned pool_size;

unsigned int dw2_heap_pool(int on) { (void)on; return 0; }
unsigned int dw2_heap_pool_size(void) { return pool_size; }
void dw2_mknj_plates_open(void) {}
void CheckHitBrokenObject(void) {}
void CheckArrowHitUnit(void) {}
void CheckInvolve(void) {}
void CheckHitFallenObject(void) {}
void combo_disp_start(unsigned short count) { (void)count; }
int check_hit(DData *attacker, DData *target)
{
    assert(attacker != target);
    ++calls[target - gDData];
    return 1;
}

static void battle(int capacity)
{
    const int target[] = {1, 27, 63, 64, 127, 128, 191, 192, DISP_UNITS_MAX - 1};
    int flags = 0;
    Attack attack = { .start = 2, .end = 9 };
    Motion swing = { .frame = 4, .step = 1, .attack = &attack, .kind = 128 };
    Motion idle = { .flags = &flags };
    Info side[2] = {{ .team = 0 }, { .team = 1 }};
    gMaxDispCnt = 20;
    pool_size = capacity == DISP_UNITS_MAX ? 0x10000000u : 0;
    MOD(UNIT_PERCENT) = capacity > 28 ? 100 : 0;
    dw2_disp_battle();
    dw2_disp_open();
    assert(DISP_UNITS == capacity);
    assert((dw2_hit_more != NULL) == (capacity > 64));
    gDData = calloc(capacity, sizeof *gDData);
    assert(gDData);
    memset(calls, 0, sizeof calls);
    for (unsigned k = 0; k < sizeof target / sizeof *target && target[k] < capacity; ++k) {
        DData *other = gDData + target[k];
        other->active = 1;
        other->info = &side[1];
        other->motion = &idle;
    }
    DData *unit = gDData;
    unit->active = 1;
    unit->mode = 2;
    unit->info = &side[0];
    unit->motion = &swing;
    CheckAttack();
    CheckAttack();
    for (unsigned k = 0; k < sizeof target / sizeof *target && target[k] < capacity; ++k)
        assert(calls[target[k]] == 1);

    /* A slot can idle for many ticks before a different swing reuses it. */
    unit->motion = &idle;
    CheckAttack();
    CheckAttack();
    assert(unit->hitmask.mask == 0);
    if (capacity > 64)
        for (int i = 0; i < DW2_HIT_MORE_WORDS; ++i)
            assert(dw2_hit_more[i] == 0);
    unit->motion = &swing;
    CheckAttack();
    swing.frame = attack.end;
    CheckAttack();
    assert(unit->hitmask.mask == 0);
    swing.frame = 4;
    CheckAttack();
    for (unsigned k = 0; k < sizeof target / sizeof *target && target[k] < capacity; ++k)
        assert(calls[target[k]] == 3);

    /* Close with live bits, then the next battle must start clean. */
    free(gDData);
    free(dw2_hit_more);
    free(dw2_disp_list_at);
    dw2_disp_closed();
}

int main(void)
{
    assert(sizeof(DData) == (sizeof(void *) == 8 ? 0x2250 : 0x21e0));
    assert(offsetof(DData, mode) == (sizeof(void *) == 8 ? 0x44 : 0x2c));
    battle(28);
    battle(DISP_UNITS_MAX);
    battle(DISP_UNITS_DIGEST);
    battle(DISP_UNITS_MAX);
    battle(28);
    return 0;
}
