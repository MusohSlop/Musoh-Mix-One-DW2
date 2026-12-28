#ifndef DW2_DISP_SLOTS_H
#define DW2_DISP_SLOTS_H
/* disp_slots.h: the display slots (gDData, 008_mdlview/025_dispunit): first the units' slots, then as many for
   horses; and the display list the units in view are put on each frame (gDispList).

   On the PS2 there are 28 of each and the list holds 64: of the units in view only the nearest (a stage's
   gMaxDispUnitGame, 20 in the US and Japanese releases) are drawn, and only units in a slot are drawn, hit, pushed,
   knocked down and given a shadow or a name.

   PC: UNIT COUNT above 0% gives a battle DISP_UNITS_MAX slots of each kind and a list of DISP_LIST_MAX, in
   memory of their own beside the heap. SortDispList keeps the nearest units up to a share of the extra units in
   view. At 100% they all take part. At 0% the numbers are the PS2's and the slots are where the
   PS2 had them, in the game's heap. DISP_UNITS and DISP_LIST are the battle's own numbers, set when its slots are
   made (InitDispBuffer) and kept until they are freed (FreeDispBuffer).

   The port adds no memory of its own to the program for this beyond a few words (zero: the PS2's numbers and the
   game's own list and name plates), so that with the switch off every object lies where it did; with it on, the
   list, the name plates and the hits beyond slot 64 are taken from the pool with the slots. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* (3072: every soldier of the biggest battle, 330 groups of 9 on the field at once with every group on it
   (field_slots.h), can be in view; 128 in a run that writes a digest, whose memory keeps its old size: heap.c) */
#define DISP_UNITS_MAX 3072
#define DISP_UNITS_DIGEST 128
#define DISP_LIST_MAX (DISP_UNITS_MAX * 2)
extern int dw2_disp_more, dw2_disp_list_more;  /* 0 (the PS2's numbers), or the battle's slots and entries beyond them */
#define DISP_UNITS (28 + dw2_disp_more)
#define DISP_LIST (64 + dw2_disp_list_more)
/* the display list's entries: the pool's while the battle has more than the PS2's, else the game's gDispList
   (a unit defines gDispList as DW2_DISP_LIST(EntryType, gDispList): the inner name is the game's array) */
extern void *dw2_disp_list_at;
#define DW2_DISP_LIST(type, game) ((type *)(dw2_disp_list_at ? dw2_disp_list_at : (void *)(game)))
/* CheckAttack: an attacker's hits on the targets from slot 64 on, (DISP_UNITS_MAX - 64) / 64 words for each slot */
extern unsigned long long *dw2_hit_more;
#define DW2_HIT_MORE_WORDS ((DISP_UNITS_MAX - 64 + 63) / 64)
/* One past the last extended word touched in the current swing, per slot. */
extern unsigned char dw2_hit_words_used[DISP_UNITS_MAX];
/* the name plates (MKNJ_DrawName.c): the pool's, two frames' of DISP_UNITS, or 0 for the game's MKNJ_NamePkt */
extern void *dw2_mknj_plates;
void dw2_mknj_plates_open(void);   /* MKNJ_DrawName.c: the pool's plates, copied from the game's */
int dw2_disp_budget(int eligible, int capacity);   /* how many of the sorted candidates can take a slot */
/* the slots' memory: expanded above 0%, the game's heap otherwise (port/src/disp_slots.c) */
void dw2_disp_battle(void);     /* InitDispData: the slots InitDispBuffer makes next are a battle's (not a menu's) */
void dw2_disp_open(void);       /* InitDispBuffer, before the slots are made: choose the numbers and the memory */
void dw2_disp_made(void);       /* after they are made: further allocations go to the heap again */
void dw2_disp_closed(void);     /* FreeDispBuffer, after they are freed: the PS2's numbers again */
#else
#define DISP_UNITS 28
#define DISP_LIST 64
#endif
#define DISP_SLOTS (DISP_UNITS * 2)
#endif
