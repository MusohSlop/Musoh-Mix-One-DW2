/* port/src/disp_slots.c: UNIT COUNT, the display slots of a battle (include/disp_slots.h).

   The PS2 game draws a unit only while it has one of the 28 display slots (gDData, in the heap), and gives the slots
   to the nearest of the units in view, a stage's gMaxDispUnitGame of them (20 in the US and Japanese releases, 24 in
   the European ones). The rest of the units in view are not drawn, and since the hits, the bodies knocking each other
   over, the pushing apart, the shadows and the names all go by the slots, they take no part either.

   Above 0% when a battle's slots are made (InitDispData; the character select and the results screen
   make slots of their own, which stay the PS2's), the battle gets DISP_UNITS_MAX slots for units
   and as many for horses, a display list of DISP_LIST_MAX and every slot available (mods.c holds gMaxDispCnt at
   DISP_UNITS). Each frame the game ranks candidates within the camera and fog range. At 100% all of them
   can take part. Their memory is a pool beside the heap (heap.c dw2_heap_pool), so the heap,
   which has the PS2's size, keeps its room for the rest. At 0% the battle's slots are the PS2's: their
   number, their place in the heap and the list's length, so the game runs as it did, tick for tick.

   Also from the pool, for such a battle: the list's entries (16 bytes each, as on the PS2), the name plates (copies of
   the game's, MKNJ_DrawName.c) and, per attacker, which targets from the 64th slot on its attack has hit (CheckAttack;
   the slot's own 64-bit mask holds the first 64). Without the switch the port adds only the words below to the
   program, all zero, and the game uses its own list and plates. */
#include "dw2_disp_list.h"
#include "pc_mods.h"

void dw2_log(const char *a, const char *b);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
unsigned int dw2_heap_pool(int on);
unsigned int dw2_heap_pool_size(void);
void *malloc(__SIZE_TYPE__ n);
void *memset(void *p, int c, __SIZE_TYPE__ n);

/* all zero until a battle loads with the switch on (no initialised data: see disp_slots.h) */
int dw2_disp_more, dw2_disp_list_more, dw2_disp_ready;
void *dw2_disp_list_at, *dw2_mknj_plates;
unsigned long long *dw2_hit_more;
unsigned char dw2_hit_words_used[DISP_UNITS_MAX];

extern int gMaxDispCnt;
static int big, battle, stage_limit, candidates, budget;

void dw2_disp_battle(void)
{
    battle = 1;
    stage_limit = gMaxDispCnt;    /* InitDispData has just applied the stage's original limit. */
    candidates = budget = 0;
}

/* Use a percentage of the actual extra crowd, not of the 3072-slot pool.
   On a stage with a limit of 20 and 120 candidates, 50% gives 70. */
int dw2_disp_budget(int eligible, int capacity)
{
    int n = eligible < capacity ? eligible : capacity;
    int percent = MOD(UNIT_PERCENT);
    candidates = eligible;
    if (dw2_disp_more && n > stage_limit && percent < 100)
        n = stage_limit + ((n - stage_limit) * percent + 50) / 100;
    budget = n;
    return n;
}

/* The existing DW2_UNITLOG probe also reports what the sliders asked for. */
void dw2_disp_report(void)
{
    extern float Fog_inf[6], Far_plus;
    char line[164];
    snprintf(line, sizeof line, "units %d%% base %d eligible %d budget %d fog %d%% near %.1f far %.1f clip %.1f alpha %.0f",
             MOD(UNIT_PERCENT), stage_limit, candidates, budget, MOD(FOG_PERCENT),
             Fog_inf[2], Fog_inf[3], Far_plus + 5000.0f, Fog_inf[0]);
    dw2_log("visibility: ", line);
}

void dw2_disp_open(void)
{
    dw2_disp_ready = 0;
    big = MOD(UNIT_PERCENT) && battle;
    battle = 0;
    dw2_disp_more = 0;
    dw2_disp_list_more = 0;
    dw2_disp_list_at = 0;
    dw2_hit_more = 0;
    dw2_mknj_plates = 0;
    if (!big)
        return;
    dw2_heap_pool(1);       /* (malloc takes from the pool until dw2_disp_made) */
    {   /* (the pool's room: DISP_UNITS_MAX slots of each kind, or in a digest run the 128 it held before) */
        int units = dw2_heap_pool_size() >= 0x10000000u ? DISP_UNITS_MAX : DISP_UNITS_DIGEST;
        dw2_disp_more = units - 28;
        dw2_disp_list_more = units * 2 - 64;
    }
    dw2_disp_list_at = malloc(DISP_LIST_MAX * sizeof(DisplayEntry));
    memset(dw2_disp_list_at, 0, DISP_LIST_MAX * sizeof(DisplayEntry));
    dw2_hit_more = malloc(sizeof *dw2_hit_more * DISP_UNITS_MAX * DW2_HIT_MORE_WORDS);
    memset(dw2_hit_more, 0, sizeof *dw2_hit_more * DISP_UNITS_MAX * DW2_HIT_MORE_WORDS);
    memset(dw2_hit_words_used, 0, sizeof dw2_hit_words_used);
    dw2_mknj_plates_open();
}

void dw2_disp_made(void)
{
    char line[96];
    dw2_disp_ready = 1;
    if (!big)
        return;
    snprintf(line, sizeof line, "%d slots for units and %d for horses, %u KB beside the heap", DISP_UNITS,
             DISP_UNITS, dw2_heap_pool(0) / 1024);
    dw2_log("unit count: ", line);
}

void dw2_disp_closed(void)
{
    dw2_disp_ready = 0;
    big = 0;
    stage_limit = candidates = budget = 0;
    dw2_disp_more = 0;
    dw2_disp_list_more = 0;
    dw2_disp_list_at = 0;
    dw2_hit_more = 0;
    dw2_mknj_plates = 0;
}
