/* Linked only by check_battle_pickup.py. Place an item within reach,
   then let the game collect it, ask for consent and write both saves.
   On a separate boot, require the real Continue path to restore a stage. */
#include <stdlib.h>
#include "049_item.h"
#include "050_memcard.h"

extern ItemPicker gPlayerData;
extern unsigned dw2_script_clock(void);
extern void dw2_log(const char *, const char *);
extern int SetItem(unsigned, const void *, int, __INTPTR_TYPE__);
extern void __real_GameLoopSave(void);
extern void __real_SetItemResult(int, __INTPTR_TYPE__);
extern void __real_scenario_load_stage_status(void);
extern int __real_Mc2ExtSysMakeWrite(int);

static int placed, collected, restored, icon_written;

/* Check the pointer before the next step hands it to the allocator.
   Some heap layouts tolerate a bad free without an immediate crash. */
int __wrap_Mc2ExtSysMakeWrite(int step)
{
    void *work = Mc2Data.work;
    int result = __real_Mc2ExtSysMakeWrite(step);
    if (work != Mc2Data.work) {
        dw2_log("card test: icon writer changed the work pointer", 0);
        exit(6);
    }
    if (step == 1) icon_written = 1;
    return result;
}

void __wrap_scenario_load_stage_status(void)
{
    __real_scenario_load_stage_status();
    restored = 1;
}

void __wrap_SetItemResult(int type, __INTPTR_TYPE__ actor)
{
    __real_SetItemResult(type, actor);
    if (type == 24) ++collected;
}

void __wrap_GameLoopSave(void)
{
    unsigned tick = dw2_script_clock();
    if (getenv("DW2_EXPECT_CONTINUE")) {
        if (!restored) exit(2);
        if (tick >= 5300) {
            dw2_log("card test: restored battle", 0);
            exit(0);
        }
    } else {
        if (restored) exit(3);
        if (!placed && tick >= 5600) {
            if (!gPlayerData.unit || !SetItem(24, gPlayerData.unit->pos, -1, 0)) exit(4);
            placed = 1;
        }
        /* The save prompt runs inside GameLoopSave. Getting back to this
           entry also checks that the game returned to the battle loop. */
        if (tick >= 6400) {
            if (collected != 1 || !icon_written) exit(5);
            dw2_log("card test: collected pickup", 0);
            exit(0);
        }
    }
    __real_GameLoopSave();
}
