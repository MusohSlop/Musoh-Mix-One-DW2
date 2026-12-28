#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_disp_list.h"

void InitDispList(void)
{
    DisplayEntry *list = dw2_display_list();
    int i;
    for (i = 0; i < DISP_LIST; ++i) {
        list[i].actor = 0;
        list[i].distance = 0;
    }
    gDispListCnt = 0;
}
#else
typedef struct DisplayListEntry { void *object; int sort; unsigned char unknown[8]; } DisplayListEntry;
extern DisplayListEntry gDispList[64];
extern int gDispListCnt;

void InitDispList(void)
{
    int i;
    DisplayListEntry *entry = gDispList;
    /* FAKEMATCH: dead init; with the dead store after the loop it keeps e the canonical register in cse2 */
    DisplayListEntry *e = 0;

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
}
#endif
