/* dispunit.c: InitDispData */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "disp_slots.h"
extern void InitDispList(void);
#else
typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[8]; } DisplayListEntry;
extern DisplayListEntry gDispList[64];
extern int gDispListCnt;
#endif
extern int gMaxDispCnt;
extern int gMaxDispUnitGame[];
extern char gModelData[];
extern void init_stage_model(int, int);
extern void init_stage_motion(int, int, int);
extern void InitDispBuffer(void *);

void InitDispData(int mode, int stage, int option)
{
    int count = gMaxDispUnitGame[stage];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int max;
#else
    int i, max;
    DisplayListEntry *entry;
    /* FAKEMATCH: dead init; with the dead store after the loop it keeps e the canonical register in cse2 */
    DisplayListEntry *e = 0;
#endif

    if (count < 0)
        count = 0;
    max = count < 29 ? count : 28;
    gMaxDispCnt = max;
    init_stage_model(mode, stage);
    init_stage_motion(mode, stage, option);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    dw2_disp_battle();
#endif
    InitDispBuffer(gModelData);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    InitDispList();
#else
    entry = gDispList;
    /* FAKEMATCH: the e = entry copy survives to the R5900 short-loop pass (loop counts 5, one cc1 NOP),
       then global-alloc gives e and entry the same register and reload deletes the no-op move */
    for (i = 63; i >= 0; i--, entry = e + 1) {
        e = entry;
        e->object = 0;
        e->sort = 0;
    }
    /* FAKEMATCH: dead store, see the init of e */
    e = 0;
    gDispListCnt = 0;
#endif
}
