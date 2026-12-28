/* The menu and save file have one preference per row. The renderer and game
   read the effective values in pc_mods.h, including the flags derived from
   selectors. Constraints never overwrite the player's own preferences. */
#ifndef PC_MOD_SETTINGS_H
#define PC_MOD_SETTINGS_H
#include "pc_mods.h"

enum {
    DW2_MOD_EDITABLE, DW2_MOD_ALL_UNITS, DW2_MOD_HIDDEN_MAP,
    DW2_MOD_AGGRESSIVE, DW2_MOD_VERY_HARD, DW2_MOD_BOTH_PRESETS
};

void dw2_mods_load(void);
void dw2_mods_save(void);
int dw2_mods_lock(int id);
int dw2_mods_set(int id, int value);
#endif
