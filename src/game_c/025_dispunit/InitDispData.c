/* dispunit.c: InitDispData */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 16-byte entries as in SortDispList (slot_A181.cpp) */
typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[__SIZEOF_POINTER__ == 8 ? 4 : 8]; } DisplayListEntry;
#else
typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[8]; } DisplayListEntry;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: DISP_LIST entries in use, the pool's for a battle with more than the PS2's (disp_slots.h) */
#include "disp_slots.h"
extern DisplayListEntry gDispList[64];
#define gDispList DW2_DISP_LIST(DisplayListEntry, gDispList)
#else
extern DisplayListEntry gDispList[64];
#endif
extern int gDispListCnt;
extern int gMaxDispCnt;
extern int gMaxDispUnitGame[];
extern char gModelData[];
extern void init_stage_model(int, int);
extern void init_stage_motion(int, int, int);
extern void InitDispBuffer(void *);

void InitDispData(int mode, int stage, int option)
{
    int count = gMaxDispUnitGame[stage];
    int i, max;
    DisplayListEntry *entry;
    /* FAKEMATCH: dead init; with the dead store after the loop it keeps e the canonical register in cse2 */
    DisplayListEntry *e = 0;

    if (count < 0)
        count = 0;
    max = count < 29 ? count : 28;
    gMaxDispCnt = max;
    init_stage_model(mode, stage);
    init_stage_motion(mode, stage, option);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_disp_battle();          /* PC: a battle's slots (EVERY UNIT DRAWN; the character select and results make theirs too) */
#endif
    InitDispBuffer(gModelData);
    entry = gDispList;
    /* FAKEMATCH: the e = entry copy survives to the R5900 short-loop pass (loop counts 5, one cc1 NOP),
       then global-alloc gives e and entry the same register and reload deletes the no-op move */
    #if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    for (i = DISP_LIST - 1; i >= 0; i--, entry = e + 1) {
#else
    for (i = 63; i >= 0; i--, entry = e + 1) {
#endif
        e = entry;
        e->object = 0;
        e->sort = 0;
    }
    /* FAKEMATCH: dead store, see the init of e */
    e = 0;
    gDispListCnt = 0;
}
