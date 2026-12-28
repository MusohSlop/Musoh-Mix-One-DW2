/* Exercise the game's actual rank/evict/admit loop with synthetic actors. */
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include "mods.h"

extern "C" {
#include "dw2_disp_list.h"

void SortDispList(void);
void SetDispList(DisplayActor *, int);
void InitDispList(void);
void InitDispData(int, int, int);

extern int gMaxDispCnt;
int gMaxDispUnitGame[] = {-1, 20, 24, 99};
char gModelData[1];
void init_stage_model(int, int) {}
void init_stage_motion(int, int, int) {}
void InitDispBuffer(void *p) { assert(p == gModelData); }

static DisplayActor actor[640];
static DisplayModel slots[DISP_UNITS_MAX];
static DisplayEntry entries[DISP_LIST_MAX + 1];
DisplayModel *gDData = slots;
int gDispListCnt;

void ClearDispModel(DisplayModel *m)
{
    assert(m && m->active && m->actor->model == m);
    m->actor->active = 0;
    m->actor->model = 0;
    m->active = 0;
}

DisplayModel *SetDispModel(DisplayActor *a)
{
    for (int i = 0; i < gMaxDispCnt; ++i) {
        DisplayModel *m = slots + i;
        if (m->active) continue;
        m->actor = a;
        a->model = m;
        m->active = a->active = 1;
        return m;
    }
    return 0;
}

}

static int sort(int total, bool reverse)
{
    assert(!gDispListCnt);
    for (int i = 0; i < total; ++i) {
        DisplayActor *a = actor + i;
        int distance = reverse ? total - i : i + 1;
        if (a->active) {
            a->model->distance = distance;
        } else {
            SetDispList(a, distance);
        }
    }
    SortDispList();
    int visible = 0;
    for (int i = 0; i < total; ++i) visible += actor[i].active;
    return visible;
}

static void test_budget(void)
{
    for (int base = 20; base <= 24; base += 4) {
        memset(slots, 0, sizeof slots);
        memset(actor, 0, sizeof actor);
        MOD(UNIT_PERCENT) = 0;
        gMaxDispCnt = base;
        dw2_disp_battle();
        assert(sort(60, false) == base);
        assert(sort(60, true) == base);
        assert(actor[59].active && !actor[0].active);
        dw2_disp_closed();
        memset(slots, 0, sizeof slots);
        memset(actor, 0, sizeof actor);
        dw2_disp_battle();
        gMaxDispCnt = 128;
        dw2_disp_more = 100;
        dw2_disp_list_more = 192;
        dw2_disp_list_at = entries;
        for (int p = 0; p <= 100; ++p) {
            MOD(UNIT_PERCENT) = p;
            assert(dw2_disp_budget(0, 128) == 0);
            assert(dw2_disp_budget(8, 128) == 8);
            assert(dw2_disp_budget(130, 128) == base + ((128 - base) * p + 50) / 100);
            assert(sort(base + 100, p % 2) == base + p);
            for (int i = 0; i < base + 100; ++i)
                assert(actor[i].active == (p % 2 ? i >= 100 - p : i < base + p));
        }
        /* The nearest actors now occupy high slots. Keep scanning them. */
        MOD(UNIT_PERCENT) = 10;
        assert(sort(base + 100, true) == base + 10);
        MOD(NO_MODEL_CULL) = 1;
        assert(sort(base + 100, false) == base + 10);
        assert(actor[base + 99].active);
        MOD(NO_MODEL_CULL) = 0;
        assert(sort(base + 100, false) == base + 10);
        assert(!actor[base + 99].active);
        dw2_disp_closed();
    }
}

static void test_initialization(void)
{
    const int expected[] = {0, 20, 24, 28};
    for (int stage = 0; stage < 4; ++stage) {
        gDispListCnt = 2;
        memset(gDispList, 0x5a, sizeof gDispList);
        InitDispData(0, stage, 0);
        assert(gMaxDispCnt == expected[stage] && !gDispListCnt);
        for (int i = 0; i < 64; ++i)
            assert(!gDispList[i].actor && !gDispList[i].distance);
        dw2_disp_closed();
    }
}

static void test_settled_crowd(void)
{
    memset(slots, 0, sizeof slots);
    memset(actor, 0, sizeof actor);
    gMaxDispCnt = 20;
    dw2_disp_battle();
    gMaxDispCnt = DISP_UNITS_MAX;
    dw2_disp_more = DISP_UNITS_MAX - 28;
    dw2_disp_list_more = DISP_LIST_MAX - 64;
    dw2_disp_list_at = entries;
    MOD(UNIT_PERCENT) = 100;
    memset(entries, 0x5a, sizeof entries);
    InitDispList();
    for (int i = 0; i < DISP_LIST_MAX; ++i)
        assert(!entries[i].actor && !entries[i].distance);
    assert(entries[DISP_LIST_MAX].distance == 0x5a5a5a5a);

    /* Check the last entry and leave the guard beyond it untouched. */
    gDispListCnt = DISP_LIST_MAX - 1;
    SetDispList(actor, 900);
    SetDispList(actor + 1, 800);
    assert(entries[DISP_LIST_MAX - 1].actor == actor && actor[1].overflow);
    assert(gDispListCnt == DISP_LIST_MAX && entries[DISP_LIST_MAX].distance == 0x5a5a5a5a);
    InitDispList();

    /* Two tied arrivals and one farther resident. The exchange sort reverses
       the two arrivals before nearest-first admission. Keep the high slot. */
    DisplayModel *high = slots + DISP_UNITS_MAX - 1;
    high->actor = actor + 2;
    actor[2].model = high;
    high->active = actor[2].active = 1;
    high->distance = 200;
    slots[2].actor = actor + 3;
    actor[3].model = slots + 2;
    slots[2].active = actor[3].active = 1;
    slots[2].distance = 50;
    actor[0].extra_sort = actor[1].extra_sort = 1;
    actor[1].mount = high;
    SetDispList(actor, 5);
    SetDispList(actor + 1, 5005);
    assert(entries[0].distance == 5005 && entries[1].distance == 5005);
    actor[2].extra_sort = 1;
    SortDispList();
    assert(actor[0].model == slots && actor[1].model == slots + 1);
    assert(actor[2].model == high && high->distance == 200);
    actor[0].extra_sort = actor[1].extra_sort = actor[2].extra_sort = 0;
    assert(sort(630, false) == 630);
    assert(sort(630, true) == 630);
    assert(!gDispListCnt && actor[2].model == high);
    SetDispList(actor + 630, 17);
    SetDispList(actor + 631, 9);
    SortDispList();
    assert(actor[631].model == slots + 629 && actor[630].model == slots + 630);
    MOD(UNIT_PERCENT) = 0;
    MOD(NO_MODEL_CULL) = 1;
    assert(sort(632, false) == 632 && actor[631].overflow);
    MOD(NO_MODEL_CULL) = 0;
    assert(sort(632, false) == 20 && !actor[631].active && actor[2].model == high);
    dw2_disp_closed();
}

extern "C" void test_display_sort(void)
{
    bool wide = sizeof(void *) == 8;
    assert(offsetof(DisplayActor, model) == (wide ? 0x98 : 0x84));
    assert(offsetof(DisplayActor, mount) == (wide ? 0xa0 : 0x88));
    assert(offsetof(DisplayActor, overflow) == (wide ? 0x211 : 0x1e1));
    assert(offsetof(DisplayModel, active) == (wide ? 0x3e : 0x26));
    assert(offsetof(DisplayModel, distance) == (wide ? 0x46 : 0x2e));
    test_initialization();
    test_budget();
    test_settled_crowd();
}
