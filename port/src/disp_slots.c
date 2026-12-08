/* port/src/disp_slots.c: EVERY UNIT DRAWN, the display slots of a battle (include/disp_slots.h).

   The PS2 game draws a unit only while it has one of the 28 display slots (gDData, in the heap), and gives the slots
   to the nearest of the units in view, a stage's gMaxDispUnitGame of them (20 in the US and Japanese releases, 24 in
   the European ones). The rest of the units in view are not drawn, and since the hits, the bodies knocking each other
   over, the pushing apart, the shadows and the names all go by the slots, they take no part either.

   With the switch on when a battle's slots are made (InitDispData; the character select and the results screen
   make slots of their own, which stay the PS2's), the battle gets DISP_UNITS_MAX slots for units
   and as many for horses, a display list of DISP_LIST_MAX and every slot in use (mods.c holds gMaxDispCnt at
   DISP_UNITS), so every unit the game puts in view (unit_algo_one: in front of the camera and nearer than the fog's
   far range) is drawn and takes part. Their memory is a pool beside the heap (heap.c dw2_heap_pool), so the heap,
   which has the PS2's size, keeps its room for the rest. Without the switch the battle's slots are the PS2's: their
   number, their place in the heap and the list's length, so the game runs as it did, tick for tick.

   Also from the pool, for such a battle: the list's entries (16 bytes each, as on the PS2), the name plates (copies of
   the game's, MKNJ_DrawName.c) and, per attacker, which targets from the 64th slot on its attack has hit (CheckAttack;
   the slot's own 64-bit mask holds the first 64). Without the switch the port adds only the words below to the
   program, all zero, and the game uses its own list and plates. */
#include "disp_slots.h"
#include "pc_mods.h"

void dw2_log(const char *a, const char *b);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
unsigned int dw2_heap_pool(int on);
unsigned int dw2_heap_pool_size(void);
void *malloc(__SIZE_TYPE__ n);
void *memset(void *p, int c, __SIZE_TYPE__ n);

/* all zero until a battle loads with the switch on (no initialised data: see disp_slots.h) */
int dw2_disp_more, dw2_disp_list_more;
void *dw2_disp_list_at, *dw2_mknj_plates;
unsigned long long *dw2_hit_more;

static int big, battle;

void dw2_disp_battle(void)
{
    battle = 1;
}

void dw2_disp_open(void)
{
    big = MOD(ALL_UNITS) && battle;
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
    dw2_disp_list_at = malloc(DISP_LIST_MAX * 16);
    memset(dw2_disp_list_at, 0, DISP_LIST_MAX * 16);
    dw2_hit_more = malloc(sizeof *dw2_hit_more * DISP_UNITS_MAX * DW2_HIT_MORE_WORDS);
    memset(dw2_hit_more, 0, sizeof *dw2_hit_more * DISP_UNITS_MAX * DW2_HIT_MORE_WORDS);
    dw2_mknj_plates_open();
}

void dw2_disp_made(void)
{
    char line[96];
    if (!big)
        return;
    snprintf(line, sizeof line, "%d slots for units and %d for horses, %u KB beside the heap", DISP_UNITS,
             DISP_UNITS, dw2_heap_pool(0) / 1024);
    dw2_log("every unit drawn: ", line);
}

void dw2_disp_closed(void)
{
    big = 0;
    dw2_disp_more = 0;
    dw2_disp_list_more = 0;
    dw2_disp_list_at = 0;
    dw2_hit_more = 0;
    dw2_mknj_plates = 0;
}
